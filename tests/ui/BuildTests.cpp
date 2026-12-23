// tests/ui/BuildTests.cpp: tee-ui-build-tests, J2's binding over card C's tee::Build with the real Spec (sim/), in the
// root's build only (it needs the host and FMinus). The frame is driven headless, as tee-ui-tests drives it.
//
//   ui.build.frame     every Spec field that is not hidden has its control or widget on a page of the frame, and every
//                      page reads with no notes
//   ui.build.set       a knob dragged on a page sets its field in the Build (one undo step); a curve and a map written
//                      through the binding come back the same (the map's z transposed both ways)
//   ui.build.files     a build saved by the garage and loaded back is the same build (Build::diff is empty)
#include "build/BuildKit.h"

#include <algorithm>

#include "app/AppFrame.h"
#include "app/host/HostSources.h"
#include "kit/bind/Binding.h"
#include "kit/bind/host/BuildDoc.h"
#include "views/valves/ValvesWorkspace.h"

#include "tee/Build.h"
#include "tee/Sim.h"

#include <funkgui/panel/HeadlessGuiScope.h>
#include <funkgui/panel/HeadlessHost.h>

#include <chrono>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <memory>
#include <string>
#include <thread>

namespace
{
    using tee::test::build::Rig;

    BUILD_TEST(frameTest, "build.frame")
    {
        tee::ui::AppFrame& f = *rig.frame;
        int pages = 0;
        for (int w = 0; w < f.workspaceCount(); ++w)
        {
            f.show(w);
            // Every page has its tab, and every tab is above the page (J2's report, 25 Nov: TUNE's eleven tabs at the
            // smallest window ran into the page), at the smallest window and a large one.
            for (const auto& [ww, hh] : { std::pair{ 1100, 700 }, std::pair{ 1600, 1000 } })
            {
                rig.host->resize(ww, hh);
                rig.host->tick(2);
                const float top = f.inspectorRect().y;
                for (int p = 0; p < f.inspectorPageCount() && f.inspectorPageCount() > 1; ++p)   // one page: no tabs
                {
                    const funkgui::Rect t = f.inspectorTabRect(p);
                    CHECK_MSG(!t.isEmpty() && t.bottom() <= top && t.right() <= static_cast<float>(ww),
                              f.slot(w).id + " / " + f.inspectorTitle(p) + ": its tab at y " + std::to_string(t.y) + " to "
                                  + std::to_string(t.bottom()) + ", the page from " + std::to_string(top) + ", of "
                                  + std::to_string(f.inspectorPageCount()) + " pages");
                }
                // TUNE's three rows at the smallest window: its picture (not a golden), out/ui/build.frame.tune.png.
                if (f.slot(w).id == "tune" && ww == 1100)
                {
                    rig.host->tick(2);
                    TEE_DRAW(*rig.host);
                    TEE_PICTURE(*rig.host, (tee::test::build::outDir() / "build.frame.tune.png").string());
                }
            }
            for (int p = 0; p < f.inspectorPageCount(); ++p)
            {
                ++pages;
                f.showInspectorPage(p);
                // U1's pages (the placeholders', DRIVE's) must read clean; a registered workspace's own page is its
                // package's to check, and is only said here.
                if (f.placeholder(w) || f.slot(w).id == "drive")
                    CHECK_MSG(f.inspector()->notes().empty(), f.slot(w).id + " / " + f.inspectorTitle(p) + ": " + f.inspector()->notes());
                else if (!f.inspector()->notes().empty())
                    std::printf("  note (%s's own page): %s", f.slot(w).id.c_str(), f.inspector()->notes().c_str());
            }
        }
        const std::vector<int> shown = f.fieldsShown();
        // A field the engine does not read in this build's state is declared so on a page (`absent "path" "reason"`,
        // J2's kit; the frame collects them: AppFrame::fieldsNotRead, U1's), with its reason, instead of being shown
        // (the lead's ruling, 29 Nov: one declaration, the page's). Covered: shown, or declared not read.
        const std::vector<int> notRead = f.fieldsNotRead();
        int fields = 0, hidden = 0, declared = 0;
        for (int i = 0; i < rig.doc->count(); ++i)
        {
            const tee::ui::FieldInfo& info = rig.doc->info(i);
            const bool there = std::find(shown.begin(), shown.end(), i) != shown.end();
            const bool absent = std::binary_search(notRead.begin(), notRead.end(), i);
            (info.hidden ? hidden : fields) += 1;
            declared += !there && absent ? 1 : 0;
            if (info.hidden)
                CHECK_MSG(!there, info.path + " is hidden and shown");
            else
                CHECK_MSG(there || absent, info.path + " is on no page and declared nowhere as not read");
            // Hover help (the owner's ask): every control a person sets says what it does: its field's ui::help.
            CHECK_MSG(info.hidden || !info.help.empty(), info.path + " has no ui::help: its tooltip would say only its range");
        }
        std::printf("  %d Spec fields a person sets (and %d hidden) in %zu sections, on %d inspector pages of %d workspaces;"
                    " %d declared not read in this build\n",
                    fields, hidden, tee::ui::sectionsOf(*rig.doc).size(), pages, f.workspaceCount(), declared);
        return 0;
    }

    // U2: the VALVES cam editor's handles on the real Spec: the intake cam's peak dragged (its centreline and lift)
    // and its closing seat mark (its seat and 1 mm durations), each one step of undo that puts every field it moved
    // back exactly. Run as part of build.set (a drag sets its fields, one undo step).
    void valvesDragTest(Rig& rig)
    {
        tee::ui::AppFrame& f = *rig.frame;
        const int w = f.find("valves");
        CHECK(w >= 0);
        if (w < 0)
            return;
        f.show(w);
        rig.host->tick(5);
        const char* paths[] = { "valve.inCentre", "valve.inLift", "valve.inDurSeat", "valve.inDur1mm" };
        int idx[4];
        for (int i = 0; i < 4; ++i)
        {
            idx[i] = rig.doc->find(paths[i]);
            CHECK_MSG(idx[i] >= 0, paths[i]);
            if (idx[i] < 0)
                return;
        }
        const auto values = [&] {
            std::vector<double> v;
            for (int i : idx)
                v.push_back(rig.doc->get(i));
            return v;
        };
        for (const int h : { 0, 2 })   // the peak, the closing seat mark
        {
            const funkgui::Point at = tee::ui::valvesHandle(f.workspace(w), h);
            CHECK_MSG(at.x >= 0.0f, "no handle " + std::to_string(h));
            if (at.x < 0.0f)
                return;
            const std::vector<double> before = values();
            rig.host->drag(at.x, at.y, at.x + 24.0f, at.y - (h == 0 ? 20.0f : 0.0f), 8);
            const std::vector<double> after = values();
            if (h == 0)
                CHECK(after[0] > before[0] && after[1] > before[1] && after[2] == before[2] && after[3] == before[3]);
            else
                CHECK(after[2] > before[2] && after[3] > before[3] && after[0] == before[0] && after[1] == before[1]
                      && std::fabs((after[2] - after[3]) - (before[2] - before[3])) < 1e-6);
            CHECK(rig.build->undo());
            CHECK_MSG(values() == before, std::string("handle ") + std::to_string(h) + ": one undo puts every field back");
            std::printf("  VALVES handle %d: dragged and undone in one step\n", h);
        }
    }

    BUILD_TEST(setTest, "build.set")
    {
        tee::ui::AppFrame& f = *rig.frame;
        // The first knob of a number field on any inspector page, in sight: dragged up, its field in the Build moves;
        // undo puts it back.
        bool dragged = false;
        for (int w = 0; w < f.workspaceCount() && !dragged; ++w)
        {
            f.show(w);
            for (int p = 0; p < f.inspectorPageCount() && !dragged; ++p)
            {
                f.showInspectorPage(p);
                rig.host->tick(5);
                tee::ui::FieldPage& page = *f.inspector();
                for (int k = 0; k < page.params().count() && !dragged; ++k)
                {
                    const tee::ui::FieldInfo& info = rig.doc->info(page.params().field(k));
                    if (info.kind != tee::ui::FieldKind::number || info.def >= info.max)
                        continue;
                    // the control as shown: Rows' value box (scrubbed by a drag to the right), else the knob (up)
                    const funkgui::Rect r = f.inspectorValueRect(info.path);
                    if (r.w <= 0.0f || r.y < f.inspectorRect().y || r.bottom() > f.inspectorRect().bottom())
                        continue;
                    const double before = rig.doc->get(page.params().field(k));
                    if (f.inspectorRows() != nullptr)
                        rig.host->drag(r.centreX(), r.centreY(), r.centreX() + 50.0f, r.centreY(), 10);
                    else
                        rig.host->drag(r.centreX(), r.centreY(), r.centreX(), r.centreY() - 50.0f, 10);
                    const double after = rig.doc->get(page.params().field(k));
                    CHECK_MSG(after > before, info.path);
                    CHECK(rig.build->undo());
                    CHECK_MSG(rig.doc->get(page.params().field(k)) == before, info.path);
                    std::printf("  dragged %s from %g to %g and back\n", info.path.c_str(), before, after);
                    dragged = true;
                }
            }
        }
        CHECK(dragged);
        valvesDragTest(rig);
        // Tables through the binding, both ways.
        for (int i = 0; i < rig.doc->count(); ++i)
        {
            const tee::ui::FieldInfo& info = rig.doc->info(i);
            if (info.kind == tee::ui::FieldKind::curve)
            {
                tee::ui::Curve16 c;
                c.n = 4;
                for (std::size_t k = 0; k < 4; ++k)
                {
                    c.x[k] = info.axisLo[0] + (info.axisHi[0] - info.axisLo[0]) * static_cast<double>(k) / 3.0;
                    c.y[k] = info.min + (info.max - info.min) * 0.1 * static_cast<double>(k + 1);
                }
                rig.doc->setCurve(i, c);
                const tee::ui::Curve16 back = rig.doc->curve(i);
                bool same = back.n == 4;
                for (std::size_t k = 0; k < 4; ++k)
                    same = same && std::fabs(back.x[k] - c.x[k]) < 1e-3 * (1.0 + std::fabs(c.x[k]))
                        && std::fabs(back.y[k] - c.y[k]) < 1e-3 * (1.0 + std::fabs(c.y[k]));
                CHECK_MSG(same, info.path);
            }
            if (info.kind == tee::ui::FieldKind::map)
            {
                tee::ui::Map16 m;
                m.nx = 3;
                m.ny = 2;
                m.x = { 1, 2, 3 };
                m.y = { 10, 20 };
                for (std::size_t j = 0; j < 2; ++j)
                    for (std::size_t k = 0; k < 3; ++k)
                        m.z[j][k] = info.min + (info.max - info.min) * (0.1 * static_cast<double>(k) + 0.3 * static_cast<double>(j));
                rig.doc->setMap(i, m);
                const tee::ui::Map16 back = rig.doc->map(i);
                bool same = back.nx == 3 && back.ny == 2;
                for (std::size_t j = 0; j < 2; ++j)
                    for (std::size_t k = 0; k < 3; ++k)
                        same = same && std::fabs(back.z[j][k] - m.z[j][k]) < 1e-3 * (1.0 + std::fabs(m.z[j][k]));
                CHECK_MSG(same, info.path);
                // And the Build's own layout: z[i][j] at x[i], y[j] (x of 3 points, y of 2: z[2][1] after x's and y's).
                const std::vector<double>& v = rig.build->values(rig.build->fieldOf("spec." + info.path));
                CHECK_MSG(v.size() > 32 + 2 * 16 + 1 && std::fabs(v[32 + 2 * 16 + 1] - m.z[1][2]) < 1e-3 * (1.0 + std::fabs(m.z[1][2])),
                          info.path);
            }
        }
        return 0;
    }

    BUILD_TEST(filesTest, "build.files")
    {
        // Change a few values, save as a name, change them again, load it back: the same build.
        for (int i = 0; i < rig.doc->count() && i < 40; ++i)
        {
            const tee::ui::FieldInfo& info = rig.doc->info(i);
            if (!info.table() && !info.hidden)
                rig.doc->set(i, info.min + (info.max - info.min) * 0.37);
        }
        const tee::Build saved = *rig.build;
        tee::ui::FrameServices s = tee::ui::buildServices(*rig.build, TEE_UI_BUILDS_DIR, rig.user, {});
        std::string error;
        CHECK_MSG(s.save("ui-round-trip", error), error);
        for (int i = 0; i < rig.doc->count() && i < 40; ++i)
            if (!rig.doc->info(i).table() && !rig.doc->info(i).hidden)
                rig.doc->set(i, rig.doc->info(i).def);
        const auto names = s.builds();
        CHECK(std::find(names.begin(), names.end(), "ui-round-trip") != names.end());
        CHECK_MSG(s.load("ui-round-trip", error), error);
        const auto diff = tee::Build::diff(saved, *rig.build);
        CHECK_MSG(diff.empty(), diff.empty() ? std::string() : diff.front().path);
        std::filesystem::remove(rig.user / "ui-round-trip.json");
        return 0;
    }
}

namespace
{
    // U1: the frame's dyno over card C's DynoService and the real simulator: a curve comes, an edit brings another with
    // the first kept as the ghost.
    BUILD_TEST(dynoTest, "build.dyno")
    {
        tee::DynoPlan plan;
        plan.from = 200.0;
        plan.to = 420.0;
        plan.rate = 220.0;
        plan.spacing = 20.0;
        plan.warmup = 0.6;
        tee::ui::ServiceDyno dyno(rig.sim, *rig.build, plan);
        const auto waitFor = [&](auto done) {
            for (int i = 0; i < 6000 && !done() && dyno.error().empty(); ++i)   // up to a minute
            {
                dyno.tick(0.01f);
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
            }
            return done();
        };
        // The predicted curve (card C's PredictService): coarse first, then refined.
        bool coarse = false;
        waitFor([&] {
            coarse = coarse || (!dyno.predicted().empty() && !dyno.refined());
            return !dyno.predicted().empty() && dyno.refined();
        });
        std::printf("  a coarse curve came first: %s\n", coarse ? "yes" : "no (from the cache, or at once)");
        if (dyno.predicted().empty() && dyno.error().find("lacks") != std::string::npos)
        {
            // The program has no absorbed torque yet (tel.engine.torque, card D/K3): the ribbon says the runner's words.
            std::printf("  not run here: %s\n", dyno.error().c_str());
            return 0;
        }
        CHECK_MSG(!dyno.predicted().empty(), dyno.error());
        CHECK(dyno.before().empty());
        const tee::ui::DynoTrace first = dyno.predicted();
        std::printf("  predicted: %zu points, peak torque %.1f N m at %.0f rad/s\n", first.speed.size(),
                    first.peakTorque().value, first.peakTorque().speed);
        CHECK(first.speed.size() >= 5 && first.peakTorque().value > 0.0);
        // An edit of a number field: a new curve, the old one ghosted.
        for (int i = 0; i < rig.doc->count(); ++i)
        {
            const tee::ui::FieldInfo& info = rig.doc->info(i);
            if (info.kind != tee::ui::FieldKind::number || info.hidden || info.path.rfind("engine.", 0) != 0)
                continue;
            rig.doc->beginGesture();
            rig.doc->set(i, info.min + (info.max - info.min) * 0.7);
            rig.doc->endGesture();
            std::printf("  edited %s\n", info.path.c_str());
            break;
        }
        CHECK(waitFor([&] { return !dyno.before().empty() && dyno.refined(); }));
        CHECK(dyno.before().peakTorque().value == first.peakTorque().value);
        rig.build->undo();
        return 0;
    }
}

namespace
{
    // U1: the calibration bake's adapter (card C's CalibrationBakeService: the cam, then the knock limit) over the real Spec: a build's state is one of the
    // service's words; an edit of what moves the knock limit sets the table aside at once (knockLimitAuto on) and asks a
    // bake, waiting for the edits to rest. The bake itself (some 12 s) is card C's to test: not waited for here.
    BUILD_TEST(bakeTest, "build.bake")
    {
        tee::ui::ServiceBake bake(rig.sim, *rig.build);
        bake.tick();
        const std::string first = bake.state();
        std::printf("  at load: %s\n", first.c_str());
        if (first == "no table")
            return 0;   // a program without ecu.maps.knockLimit: nothing to bake
        const int comp = rig.doc->find("engine.compression"), autoF = rig.doc->find("ecu.maps.knockLimitAuto");
        CHECK(comp >= 0 && autoF >= 0);
        const tee::ui::FieldInfo& info = rig.doc->info(comp);
        rig.doc->beginGesture();
        rig.doc->set(comp, std::min(info.max, rig.doc->get(comp) + 0.5));
        rig.doc->endGesture();
        bake.tick();
        const std::string after = bake.state();
        std::printf("  after an edit of the compression: %s\n", after.c_str());
        CHECK_MSG(after == "waiting to bake" || after.rfind("baking", 0) == 0 || after.rfind("checking", 0) == 0, after);   // "baking spark map", "baking cam" ...
        CHECK(rig.doc->get(autoF) > 0.5);   // set aside: the engine on its knock control
        CHECK(bake.error().empty());
        return 0;
    }
}

namespace
{
    // U1 (10 Dec, the lead's ask after C's find): the host's bake state as the interface's phase, the function
    // ServiceBake::status() reads it through. Ready (a bake done, its tables not yet written by tick()) is `applying`,
    // working and so not settled; every other state as before. Run directly: on the real bake Ready lasts one tick.
    // Fails under: Ready mapped to baked (or checked) as before 10 Dec.
    BUILD_TEST(bakePhaseTest, "build.bake.phase")
    {
        using S = tee::KnockBakeState;
        using P = tee::ui::BakeStatus::Phase;
        CHECK(tee::ui::bakePhaseOf(S::Ready, false) == P::applying && tee::ui::bakePhaseOf(S::Ready, true) == P::applying);
        tee::ui::BakeStatus b;
        b.phase = tee::ui::bakePhaseOf(S::Ready, false);
        CHECK(b.working());
        CHECK(tee::ui::bakePhaseOf(S::NoTable, false) == P::none);
        CHECK(tee::ui::bakePhaseOf(S::Current, false) == P::baked && tee::ui::bakePhaseOf(S::Current, true) == P::checked);
        CHECK(tee::ui::bakePhaseOf(S::Waiting, false) == P::resting);
        CHECK(tee::ui::bakePhaseOf(S::Baking, false) == P::baking);
        CHECK(tee::ui::bakePhaseOf(S::Checking, false) == P::checking);
        CHECK(tee::ui::bakePhaseOf(S::Failed, false) == P::failed);
        return 0;
    }
}

namespace
{
    // U1 (27 Nov): the bake across edits (card C's options 1 and 2) as the interface reads it, ServiceBake::status() over
    // the real Spec: first.json, its tables current once baked (the shipped bake, or the test's own where the program has
    // moved since it was shipped: it waits for that bake to land, not on the shipped one being current); an edit of the
    // compression keeps both tables playing, marked stale (their Auto switches still 0), the bake resting, said "Bakes
    // once your edits rest" and "Old tables in use until baked"; an edit of the cylinders (a table's axes) sets them
    // aside, today's words alone.
    BUILD_TEST(bakeAcrossEditsTest, "build.bake.stale")
    {
        std::vector<std::string> warnings;
        std::string error;
        CHECK_MSG(rig.build->loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / "first.json", tee::BuildPart::Whole, warnings, error), error);
        tee::ui::ServiceBake bake(rig.sim, *rig.build);
        using P = tee::ui::BakeStatus::Phase;
        const auto t0 = std::chrono::steady_clock::now();
        tee::ui::BakeStatus b;
        std::string atLoad;
        bool shippedCurrent = false;   // the first state read: the shipped bake current (else baked here)
        while (std::chrono::steady_clock::now() - t0 < std::chrono::seconds(600))
        {
            bake.tick();
            b = bake.status();
            if (atLoad.empty())
            {
                atLoad = bake.state();
                shippedCurrent = b.phase == P::baked || b.phase == P::checked;
            }
            if (b.phase == P::baked || b.phase == P::checked || b.phase == P::none || b.phase == P::failed)
                break;
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
        }
        // Which way it passed, so a tier's log shows when the content's bake has gone stale (the lead's ask, 27 Nov).
        const double took = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        if (shippedCurrent)
            std::printf("  the shipped bake was current (%s)\n", atLoad.c_str());
        else
            std::printf("  baked here in %.0f s (at load: %s; now %s, '%s')\n", took, atLoad.c_str(), bake.state().c_str(),
                        tee::ui::bakeState(b).c_str());
        if (b.phase == P::none)
            return 0;   // a program without the tables: nothing to bake
        CHECK_MSG(b.phase == P::baked || b.phase == P::checked, bake.state());
        CHECK(!b.stale() && tee::ui::bakeLine(b).empty() && tee::ui::bakeStaleLine(b).empty());
        const int comp = rig.doc->find("engine.compression"), kla = rig.doc->find("ecu.maps.knockLimitAuto"),
                  cia = rig.doc->find("ecu.maps.camInAuto"), cyl = rig.doc->find("engine.cylinders");
        CHECK(comp >= 0 && kla >= 0 && cia >= 0);
        rig.doc->beginGesture();
        rig.doc->set(comp, rig.doc->get(comp) + 0.5);
        rig.doc->endGesture();
        bake.tick();
        b = bake.status();
        std::printf("  after the compression: %s | %s\n", tee::ui::bakeLine(b).c_str(), tee::ui::bakeStaleLine(b).c_str());
        CHECK(b.phase == P::resting && b.staleSpark && b.staleCam && !b.setAside);
        CHECK_MSG(tee::ui::bakeLine(b) == "Bakes once your edits rest", tee::ui::bakeLine(b));
        CHECK_MSG(tee::ui::bakeStaleLine(b) == "Old tables in use until baked", tee::ui::bakeStaleLine(b));
        CHECK(rig.doc->get(kla) < 0.5 && rig.doc->get(cia) < 0.5);   // still in use: not set aside
        if (cyl >= 0)
        {
            rig.doc->beginGesture();
            rig.doc->set(cyl, rig.doc->get(cyl) + 1.0);
            rig.doc->endGesture();
            bake.tick();
            b = bake.status();
            std::printf("  after the cylinders: %s | '%s' (set aside %d)\n", tee::ui::bakeLine(b).c_str(), tee::ui::bakeStaleLine(b).c_str(),
                        b.setAside ? 1 : 0);
            CHECK(b.setAside && !b.stale() && tee::ui::bakeStaleLine(b).empty());
        }
        CHECK(bake.error().empty());
        return 0;
    }
}

namespace
{
    // U1: the Scope over a real SimHost: a reader that reads only when generation() moves (as ENGINE does) gets data.
    BUILD_TEST(scopeTest, "build.scope")
    {
        tee::SimHost host;
        tee::LoadOptions lo;
        lo.worker = false;
        std::string errors;
        CHECK_MSG(host.attach(rig.sim, lo, errors), errors);
        if (!host.loaded())
            return 0;
        host.prepare(lo.sampleRate, 512);
        tee::SimControls ctl;
        ctl.ignition = 2;                         // the key held: the starter turns it, then it runs
        host.setControls(ctl);
        tee::ui::SimScope scope(host);
        const int pressure = scope.find("pressure");
        CHECK(pressure >= 0);
        std::vector<float> left(512), right(512), buf(2048);
        std::uint64_t seen = 0;
        int reads = 0, longest = 0;
        for (int block = 0; block < 400; ++block)   // 4.3 s at 48 kHz
        {
            if (block == 120)
            {
                ctl.ignition = 1;
                host.setControls(ctl);
            }
            host.process(left.data(), right.data(), 512);
            host.service();
            if (block % 8 == 0 && scope.generation() != seen)   // a frame now and then, gated as ENGINE gates
            {
                seen = scope.generation();
                longest = std::max(longest, scope.read(pressure, buf.data(), static_cast<int>(buf.size())));
                ++reads;
            }
        }
        std::printf("  %d reads gated on generation(), the longest %d entries\n", reads, longest);
        CHECK(reads >= 2 && longest >= 360);
        return 0;
    }
}

namespace tee::test::build
{
    int& fails()
    {
        static int n = 0;
        return n;
    }
    void failAt(const char* file, int line, const std::string& what)
    {
        ++fails();
        std::printf("  FAIL %s:%d: %s\n", std::filesystem::path(file).filename().string().c_str(), line, what.c_str());
    }
    std::filesystem::path& outDir()
    {
        static std::filesystem::path dir = TEE_UI_OUT_DIR;
        return dir;
    }
    std::vector<std::pair<std::string, Test>>& tests()
    {
        static std::vector<std::pair<std::string, Test>> all;
        return all;
    }
}

// Frames.h: a frame a case draws with rejected Canvas calls fails that case.
void tee::test::frameFailed(const char* file, int line, const std::string& what)
{
    tee::test::build::failAt(file, line, what);
}

int main(int argc, char** argv)
{
    using namespace tee::test::build;
    const funkgui::HeadlessGuiScope gui;
    const std::string name = argc > 1 ? argv[1] : "all";
    // Which cases: "all" (ui.build): every case; "--reverse" (ui.build.reverse, nightly): every case, last first; else one
    // by name. A group of its own (the lead's ruling, 29 Nov: a long package's cases split from ui.build so it keeps its
    // time): "--group build.engine." runs every case whose name starts so; "--except" leaves cases out of any of these, a
    // group ("build.engine.", with its last dot) or one case by its whole name ("build.tune.rows")
    // (tests/ui/CMakeLists.txt, TEE_BUILD_GROUPS and TEE_BUILD_ALONE).
    // With "--list" the names are printed and nothing is run: those the other arguments choose, or every one. With
    // "--folder", the builds folder such a run has.
    const bool reverse = name == "--reverse";
    const std::string group = name == "--group" && argc > 2 ? argv[2] : std::string();
    std::vector<std::string> except;
    bool list = false, folder = false;
    for (int a = 1; a < argc; ++a)
    {
        list = list || std::string(argv[a]) == "--list";
        folder = folder || std::string(argv[a]) == "--folder";
        if (std::string(argv[a]) == "--except" && a + 1 < argc)
            except.push_back(argv[++a]);
    }
    const auto inGroup = [](const std::string& n, const std::string& g) {
        return !g.empty() && (g.back() == '.' ? n.rfind(g, 0) == 0 : n == g);
    };
    const auto excepted = [&](const std::string& n) {
        return std::any_of(except.begin(), except.end(), [&](const std::string& g) { return inGroup(n, g); });
    };
    // A ".pictures" case (a long one that only shows, nightly) runs by its name alone.
    const auto pictures = [](const std::string& n) { return n.size() > 9 && n.compare(n.size() - 9, 9, ".pictures") == 0; };
    const auto chosen = [&](const std::string& n) {
        return name == n || name == "--list"
               || ((name == "all" || reverse || inGroup(n, group)) && !pictures(n) && !excepted(n));
    };
    // A choice that chooses nothing is a slip of the pen, and is refused, not run as something else: a group without its
    // last dot, a group or a case to leave out that no case has.
    if (name == "--group" && (group.empty() || group.back() != '.'))
    {
        std::printf("--group takes the start of the cases' names with its last dot (build.engine.), not '%s'\n", group.c_str());
        return 2;
    }
    for (const std::string& g : except)
        if (std::none_of(tests().begin(), tests().end(), [&](const auto& t) { return inGroup(t.first, g); }))
        {
            std::printf("--except %s: no case has that %s (--list)\n", g.c_str(), !g.empty() && g.back() == '.' ? "start" : "name");
            return 2;
        }
    std::vector<std::pair<std::string, Test>> order = tests();
    if (reverse)
        std::reverse(order.begin(), order.end());
    if (list)
    {
        for (const auto& t : order)
            if (chosen(t.first))
                std::printf("%s\n", t.first.c_str());
        return 0;
    }
    // The reverse run writes in a folder of its own, removed first: it starts as on a clean tree wherever it runs, so a
    // case that leans on a folder another made fails there (Picture.h).
    if (reverse)
    {
        outDir() = std::string(TEE_UI_OUT_DIR) + "-reverse";
        std::error_code ec;
        if (!folder)
            std::filesystem::remove_all(outDir(), ec);
    }
    Rig rig;
    // CTest runs the entries side by side: each has a builds folder of its own (build.files writes and removes a file in
    // its, which another process's garage would see come and go)
    if (name != "all")
        rig.user += "-" + (reverse ? "reverse" : group.empty() ? name : group.substr(0, group.size() - 1));
    if (folder)
    {
        std::printf("%s\n", rig.user.filename().string().c_str());
        return 0;
    }
    using Clock = std::chrono::steady_clock;
    const auto since = [](Clock::time_point t) { return std::chrono::duration<double>(Clock::now() - t).count(); };
    const auto opening = Clock::now();
    if (!rig.open())
        return 1;
    std::printf("sim/ compiled and a frame made: %.1f s\n", since(opening));
    bool found = false, first = true;
    for (const auto& t : order)
        if (chosen(t.first))
        {
            found = true;
            if (!first)
                rig.reset();
            first = false;
            const int before = fails();
            std::printf("ui.%s\n", t.first.c_str());
            const auto from = Clock::now();
            t.second(rig);
            rig.watch->finish();   // the case's scripts left no gesture open
            std::printf("  %s  %.1f s\n", fails() == before ? "ok" : "FAILED", since(from));   // (the time, for the split)
        }
    if (!found)
        std::printf("no test named %s (--list)\n", name.c_str());
    return fails() == 0 && found ? 0 : 1;
}
