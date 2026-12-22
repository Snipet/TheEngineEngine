// tests/ui/views/PeakWordsTests.cpp: a peak's speed in words (ui/app/PeakWords.h; docs/handoffs/w-peak-words.md): the words
// themselves on curves made by hand, then GARAGE's cards, DYNO and the ribbon drawing them.
#include "ViewKit.h"

#include "app/Cockpit.h"
#include "app/Look.h"
#include "app/PeakWords.h"
#include "views/dyno/Dyno.h"
#include "views/garage/GarageView.h"
#include "views/garage/GarageWorkspace.h"

#include <funkgui/text/FontService.h>
#include <funkgui/text/TextFit.h>

namespace tee::test::views
{
    using tee::ui::DynoTrace;
    using tee::ui::PeakStyle;
    using tee::ui::Quantity;
    using tee::ui::Units;

    namespace
    {
        constexpr double kRpm = 3.14159265358979323846 / 30.0;

        DynoTrace trace(double first, double step, const std::vector<double>& torque)
        {
            DynoTrace t;
            for (std::size_t i = 0; i < torque.size(); ++i)
            {
                t.speed.push_back((first + step * static_cast<double>(i)) * kRpm);
                t.torque.push_back(torque[i]);
                t.power.push_back(torque[i] * t.speed.back());
            }
            return t;
        }
        std::string words(const DynoTrace& t, const Units& u = {}, PeakStyle style = PeakStyle::sentence)
        {
            const std::vector<std::string> w = tee::ui::peakSpeedWords(t, t.torque, u, style);
            return w.empty() ? std::string("(none)") : w.front();
        }

        // Straight pipes on the default V8 as the predictor measured it on the interface's own grid (tee-dyno --predict,
        // 22 Dec): torque flat from 2040 to 4120 rpm; two humps of power, 5160 and 6200, a trough 5 % down between.
        DynoTrace straightPipes()
        {
            DynoTrace t;
            t.name = "predicted";
            const double rpm[] = { 1000, 1347, 1693, 2040, 2387, 2733, 3080, 3427, 3773, 4120, 4467, 4813, 5160, 5507, 5853, 6200, 6400 };
            const double nm[] = { 237.1, 469.5, 479.3, 491.2, 490.8, 490.4, 496.0, 496.7, 492.5, 497.5, 485.3, 457.9, 457.1, 410.2,
                                  392.8, 384.9, 367.7 };
            for (int i = 0; i < 17; ++i)
            {
                t.speed.push_back(rpm[i] * kRpm);
                t.torque.push_back(nm[i]);
                t.power.push_back(nm[i] * rpm[i] * kRpm);
            }
            return t;
        }

        // Whether the frame draws `s` in `style`: its glyphs (their places in the font's atlas) in a row, whole.
        bool draws(const funkgui::PrimList& list, const std::string& s, const funkgui::TextStyle& style)
        {
            const auto glyphs = [](const funkgui::PrimList& l) {
                std::vector<std::pair<float, float>> out;
                for (const funkgui::Prim& p : l.prims)
                    if (static_cast<int>(p.d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::text))
                        out.push_back({ p.d0[0], p.d0[1] });
                return out;
            };
            funkgui::Canvas c(funkgui::FontService::get().atlas());
            funkgui::FrameInfo info;
            info.logicalW = info.logicalH = 2000;
            c.begin(info);
            c.text(s.c_str(), 10.0f, 10.0f, style, funkgui::Col{ 255, 255, 255, 255 });
            const auto want = glyphs(c.end()), have = glyphs(list);
            return !want.empty() && std::search(have.begin(), have.end(), want.begin(), want.end()) != have.end();
        }

        // One build whose curve is given, and nothing else.
        struct OneBuild final : tee::ui::garage::Library
        {
            std::vector<tee::ui::garage::BuildSummary> all;
            explicit OneBuild(DynoTrace t)
            {
                tee::ui::garage::BuildSummary b;
                b.id = b.name = "Straight pipes";
                b.curve = std::move(t);
                all.push_back(std::move(b));
            }
            const std::vector<tee::ui::garage::BuildSummary>& builds() const override { return all; }
            std::uint64_t revision() const override { return 1; }
            bool load(const std::string&, tee::ui::garage::Part, std::string&) override { return false; }
            bool save(std::string&) override { return false; }
            bool saveAs(const std::string&, std::string&) override { return false; }
            bool duplicate(const std::string&, std::string&, std::string&) override { return false; }
            bool remove(const std::string&, std::string&) override { return false; }
            bool revert(std::string&) override { return false; }
            bool unsaved() const override { return false; }
            std::string notes() const override { return {}; }
            void setNotes(const std::string&) override {}
        };

        // A predicted curve that is given, and runs that land when told.
        struct Curves final : tee::ui::DynoSource
        {
            DynoTrace now, none;
            std::vector<DynoTrace> runs;
            void tick(float) override {}
            const DynoTrace& predicted() const override { return now; }
            const DynoTrace& before() const override { return none; }
            bool busy() const override { return false; }
            double progress() const override { return 0.0; }
            std::uint64_t revision() const override { return 1 + runs.size(); }
            int runCount() const override { return static_cast<int>(runs.size()); }
            const DynoTrace& run(int i) const override { return runs[static_cast<std::size_t>(i)]; }
        };

        tee::ui::WorkspaceContext over(tee::ui::DemoRig& d, tee::ui::DynoSource& dyno)
        {
            return { d.ctx.doc, d.ctx.telemetry, d.ctx.scope, dyno, d.ctx.units, d.ctx.selection, d.ctx.app };
        }
    }

    VIEW_TEST(testPeakWords, "peak.words")
    {
        // a sharp top: its own speed, unrounded; two points side by side are no wider than a step
        CHECK_MSG(words(trace(3520, 500, { 200, 250, 300, 250, 200 })) == "at 4520 rpm", words(trace(3520, 500, { 200, 250, 300, 250, 200 })));
        CHECK(words(trace(3520, 500, { 200, 250, 300, 299, 200 })) == "at 4520 rpm");
        // a flat one: its ends, to the nearest 50 (5913 and 6807)
        const std::string flat = words(trace(5466, 447, { 280, 316, 319, 317, 290 }));
        CHECK_MSG(flat == "at 5900\u20136800 rpm", flat);
        // two tops: the highest first, without "at"
        const DynoTrace pipes = straightPipes();
        const std::vector<std::string> pw = tee::ui::peakSpeedWords(pipes, pipes.power, {});
        CHECK(!pw.empty() && pw.front() == "6200 or 5160 rpm");
        // the bridge is a width: the same shape (two points under the share between two tops) is one top 435 rpm wide on
        // a fine grid, two on the interface's
        const std::vector<double> dip = { 200, 300, 280, 280, 299, 200 };
        CHECK_MSG(words(trace(6000, 145, dip)) == "at 6150\u20136600 rpm", words(trace(6000, 145, dip)));
        CHECK_MSG(words(trace(3000, 350, dip)) == "3350 or 4400 rpm", words(trace(3000, 350, dip)));
        // the limiter's points are no part of the curve, however high
        DynoTrace cut = trace(3520, 500, { 200, 250, 300, 250, 400 });
        cut.limited = { 0, 0, 0, 0, 1 };
        CHECK_MSG(words(cut) == "at 4520 rpm", words(cut));
        // no curve, no words
        CHECK(words(DynoTrace{}) == "(none)");
        CHECK(tee::ui::peakPhrase("300 kW", "at 7000 rpm") == "300 kW at 7000 rpm");
        CHECK(tee::ui::peakPhrase("251 kW", pw.front()) == "251 kW, 6200 or 5160 rpm");
        CHECK(tee::ui::peakPhrase("- kW", "") == "- kW");
        return 0;
    }

    VIEW_TEST(testPeakUnits, "peak.units")
    {
        // in the person's unit of rotation: 5913 and 6807 rpm are 619.2 and 712.8 rad/s, said to the nearest 5
        Units u;
        const DynoTrace flat = trace(5466, 447, { 280, 316, 319, 317, 290 }), sharp = trace(3520, 500, { 200, 250, 300, 250, 200 });
        CHECK_MSG(words(flat, u, PeakStyle::plot) == "@ 5900\u20136800", words(flat, u, PeakStyle::plot));
        CHECK(u.choose(Quantity::rotation, "rad/s"));
        CHECK_MSG(words(flat, u) == "at 620\u2013715 rad/s", words(flat, u));
        CHECK_MSG(words(sharp, u) == "at 473 rad/s", words(sharp, u));
        CHECK_MSG(words(sharp, u, PeakStyle::plot) == "@ 473 rad/s", words(sharp, u, PeakStyle::plot));
        return 0;
    }

    VIEW_TEST(testPeakFit, "peak.fit")
    {
        // less room, shorter words, each whole: 7 px a glyph here
        const auto px = [](const std::string& s) {
            float n = 0.0f;
            for (const char c : s)
                n += (static_cast<unsigned char>(c) & 0xC0u) != 0x80u ? 7.0f : 0.0f;
            return n;
        };
        const DynoTrace t = trace(3000, 500, { 299, 300, 298, 200, 200, 296, 200 });   // 3000 to 4000, and 5500
        const std::vector<std::string> w = tee::ui::peakSpeedWords(t, t.torque, {});
        CHECK(w == std::vector<std::string>({ "3000\u20134000 or 5500 rpm", "3500 or 5500 rpm", "at 3000\u20134000 rpm", "at 3500 rpm" }));
        CHECK(tee::ui::peakWordsWithin(w, 147.0f, px) == w[0]);
        CHECK(tee::ui::peakWordsWithin(w, 146.0f, px) == w[1]);
        CHECK(tee::ui::peakWordsWithin(w, 111.0f, px) == w[3]);
        CHECK(tee::ui::peakWordsWithin(w, 10.0f, px) == w[3]);   // too narrow for any: the shortest, whole
        CHECK(tee::ui::peakWordsWithin({}, 100.0f, px).empty());
        // the narrowest card's half (232 px wide) holds a span and two tops in the real font
        const auto real = [](const std::string& s) {
            return funkgui::text::width(funkgui::FontService::get().atlas(), s.c_str(), tee::ui::look::kUnit);
        };
        CHECK(real("at 6600\u20137850 rpm") <= 100.0f && real("6200 or 5160 rpm") <= 100.0f);
        CHECK(real("at 6200 or 5160 rpm") > 100.0f && real("at 6200 / 5160 rpm") > 100.0f);   // (why "at" is left out)
        return 0;
    }

    VIEW_TEST(testPeakGarage, "peak.garage")
    {
        OneBuild library(straightPipes());
        for (const bool pilot : { false, true })
        {
            StageRig rig(pilot ? tee::ui::WorkspaceFactory(tee::ui::makeGarageViewWorkspace) : tee::ui::WorkspaceFactory(tee::ui::makeGarageWorkspace),
                         FrameSize::smallest);
            rig.demo.ctx.library = &library;
            if (pilot)   // (the View takes its library when it is made: again, its host gone first)
            {
                rig.host.reset();
                rig.open(tee::ui::makeGarageViewWorkspace, 1100, 700, tee::ui::AppFrame::stageFor(1100, 700), 2.0f);
            }
            rig.settle();
            const std::string which = pilot ? "the pilot's card" : "the card";
            CHECK_MSG(draws(TEE_DRAW(*rig.host), "6200 or 5160 rpm", tee::ui::look::kUnit), which);
            CHECK_MSG(draws(TEE_DRAW(*rig.host), "at 2050\u20134100 rpm", tee::ui::look::kUnit), which);
            CHECK_MSG(!draws(TEE_DRAW(*rig.host), "at 6200 rpm", tee::ui::look::kUnit), which);
            // in the person's unit (a card said rpm whatever was chosen)
            CHECK(rig.demo.ctx.units.choose(Quantity::rotation, "rad/s"));
            rig.settle();
            CHECK_MSG(draws(TEE_DRAW(*rig.host), "649 or 540 rad/s", tee::ui::look::kUnit), which);
        }
        // a narrow card (254 px, in a 1280 x 800 window: 111 px for each peak): two long tops, 153 px, take the shorter
        // words and do not run into the power beside them
        OneBuild longer(trace(1500, 350, { 200, 301, 300, 300, 260, 260, 300, 300, 300, 200 }));
        for (const bool pilot : { false, true })
        {
            const tee::ui::WorkspaceFactory make = pilot ? tee::ui::WorkspaceFactory(tee::ui::makeGarageViewWorkspace)
                                                         : tee::ui::WorkspaceFactory(tee::ui::makeGarageWorkspace);
            StageRig rig(make, FrameSize::smallest);
            rig.demo.ctx.library = &longer;
            rig.host.reset();
            rig.open(make, 1280, 800, tee::ui::AppFrame::stageFor(1280, 800), 2.0f);
            const std::string which = pilot ? "the pilot's narrow card" : "the narrow card";
            CHECK_MSG(draws(TEE_DRAW(*rig.host), "1850 or 3600 rpm", tee::ui::look::kUnit), which);
            CHECK_MSG(!draws(TEE_DRAW(*rig.host), "1850\u20132550 or", tee::ui::look::kUnit), which);
        }
        return 0;
    }

    VIEW_TEST(testPeakDyno, "peak.dyno")
    {
        tee::ui::DemoRig demo(4.6, tee::ui::DemoHooks::of({ "dyno" }));
        Curves curves;
        curves.now = straightPipes();
        tee::ui::WorkspaceContext ctx = over(demo, curves);
        const auto ws = tee::ui::makeDynoWorkspace(ctx);
        funkgui::HeadlessHost host(*ws, 0, 2.0f);
        host.resize(1100, 700);
        ws->place(tee::ui::AppFrame::stageFor(1100, 700));
        host.tick(30);
        CHECK(draws(TEE_DRAW(host), "kW  6200 or 5160 rpm", tee::ui::look::kUnit));
        CHECK(draws(TEE_DRAW(host), "Nm  at 2050\u20134100 rpm", tee::ui::look::kUnit));
        // a run lands: said with its places, its fuel left to its row
        DynoTrace run = straightPipes();
        run.name = "Engine 1, Regular (87)";
        curves.runs.push_back(run);
        host.tick(30);
        CHECK(draws(TEE_DRAW(host), "Engine 1 is in: 498 Nm", tee::ui::look::kBody));
        CHECK(!draws(TEE_DRAW(host), "Regular (87) is in", tee::ui::look::kBody));
        CHECK(draws(TEE_DRAW(host), "6200 or 5160 rpm", tee::ui::look::kBody));
        // beside both places and the run's name the title is short and whole, not cut through a letter (from its second
        // letter: the clip trims the first one's soft edge)
        CHECK(draws(TEE_DRAW(host), "ORQUE AND POWER", tee::ui::look::kTitle));
        CHECK(!draws(TEE_DRAW(host), "ORQUE AND POWER A", tee::ui::look::kTitle));
        picture("peak.dyno", host);
        // two lines hold no more: a run whose places are longer is said by its highest points
        DynoTrace wide = trace(1500, 350, { 200, 301, 300, 300, 260, 260, 300, 300, 300, 200 });
        CHECK_MSG(words(wide) == "1850\u20132550 or 3600\u20134300 rpm", words(wide));
        for (std::size_t i = 0; i < wide.power.size(); ++i)
            wide.power[i] = wide.torque[i] * 400.0;   // (power as long to say)
        wide.name = "Engine 12, Regular (87)";
        curves.runs.push_back(wide);
        host.tick(30);
        CHECK(draws(TEE_DRAW(host), "Engine 12 is in: 301 Nm at 1850 rpm;", tee::ui::look::kBody));
        return 0;
    }

    VIEW_TEST(testPeakRibbon, "peak.ribbon")
    {
        Curves curves;
        curves.now = straightPipes();
        Units units;
        const tee::ui::DynoRibbon ribbon(1u, curves, units);
        CHECK_MSG(ribbon.peaksText() == "498 Nm @ 2050\u20134100   250 kW, 6200 or 5160", ribbon.peaksText());
        // open, it draws them: in the frame's column (a ribbon 316 px wide)
        tee::ui::DynoRibbon open(2u, curves, units);
        open.setPlace({ 12.0f, 34.0f, 316.0f, 170.0f }, true);
        const auto drawsOpen = [&](const std::string& s) {
            funkgui::Canvas c(funkgui::FontService::get().atlas());
            funkgui::FrameInfo info;
            info.logicalW = info.logicalH = 400;
            c.begin(info);
            open.draw(c, funkgui::Theme::byIndex(0), false);
            return draws(c.end(), s, tee::ui::look::kUnit);
        };
        CHECK(drawsOpen("@ 2050\u20134100") && drawsOpen("6200 or 5160"));
        CHECK(units.choose(Quantity::rotation, "rad/s"));
        CHECK(drawsOpen("@ 215\u2013430 rad/s") && drawsOpen("649 or 540 rad/s"));
        // three long tops are wider than half the ribbon: their highest points, not the ranges over the power beside them
        CHECK(units.choose(Quantity::rotation, "rpm"));
        curves.now = trace(1500, 350, { 200, 301, 300, 300, 260, 260, 300, 300, 300, 260, 260, 299, 299, 299, 200 });
        CHECK(drawsOpen("1850 or 3600 or 5350") && !drawsOpen("1850\u20132550 or"));
        curves.now = DynoTrace{};
        CHECK_MSG(ribbon.peaksText() == "no curve yet", ribbon.peaksText());
        return 0;
    }
}
