// tests/ui/views/SectionValvesTests.cpp: the two valves of ENGINE's cylinder in section (ui/views/engine/SectionValves.h; package
// IE-3): the build's own sizes, where they stand, the line that says them, and that the stage draws them so.
//
//   ui.engine.section.sizes    2 to 5 valves stated, unstated, over the bore; no two over one another that would fit; the cam dial
//   ui.engine.section.drawn    the heads as wide on the stage as the build says, today's stage and the pilot's; the line's inks
#include "ViewKit.h"

#include "app/Look.h"
#include "views/engine/EngineModel.h"
#include "views/engine/EngineWorkspace.h"
#include "views/engine/SectionValves.h"

#include <funkgui/canvas/Prim.h>

namespace tee::test::u2
{
    std::string textFaults(const funkgui::PrimList& prims, const funkgui::Rect& stage, const std::vector<funkgui::Rect>& panels);
}

namespace
{
    using namespace tee::test::views;
    namespace en = tee::ui::engine;
    using tee::ui::FieldInfo;
    using tee::ui::MemoryDoc;
    using tee::ui::Quantity;

    std::vector<FieldInfo> withValves(const MemoryDoc& demo)
    {
        std::vector<FieldInfo> out;
        for (int i = 0; i < demo.count(); ++i)
            if (const std::string& p = demo.info(i).path; p != "valve.model" && p != "valve.valves" && p != "valve.dIn" && p != "valve.dEx")
                out.push_back(demo.info(i));
        const auto add = [&](const char* path, double lo, double hi, double def, const char* label, Quantity q, tee::ui::FieldKind kind) {
            FieldInfo f;
            f.path = path;
            f.min = lo;
            f.max = hi;
            f.def = def;
            f.label = label;
            f.quantity = q;
            f.kind = kind;
            out.push_back(f);
        };
        add("valve.model", 0, 1, 1, "Valves' model", Quantity::none, tee::ui::FieldKind::integer);
        add("valve.valves", 2, 5, 4, "Valves a cylinder", Quantity::none, tee::ui::FieldKind::integer);
        add("valve.dIn", 0, 0.08, 0, "Intake valve diameter", Quantity::length, tee::ui::FieldKind::number);
        add("valve.dEx", 0, 0.07, 0, "Exhaust valve diameter", Quantity::length, tee::ui::FieldKind::number);
        return out;
    }
    std::string said(const en::SectionValves& s)
    {
        std::string t;
        for (const en::SectionValves::Word& w : s.words)
            t += w.text;
        return t;
    }

    VIEW_TEST(testSectionValveSizes, "engine.section.sizes")
    {
        tee::ui::DemoRig demo;
        MemoryDoc doc(withValves(demo.doc));
        const tee::ui::Units units;
        const auto of = [&](double bore, int n, double in, double ex, double model = 1.0) {
            doc.set(doc.find("valve.model"), model);
            doc.set(doc.find("valve.valves"), n);
            doc.set(doc.find("valve.dIn"), in);
            doc.set(doc.find("valve.dEx"), ex);
            doc.set(doc.find("engine.bore"), bore);
            return en::sectionValves(doc, bore, units);
        };
        // the build's own
        en::SectionValves s = of(0.0825, 4, 0.0338, 0.028);
        CHECK_NEAR(s.dIn, 0.0338, 1e-12);
        CHECK_NEAR(s.dEx, 0.028, 1e-12);
        // the places are the head from below's: the 2.0 L turbo four's, and the 7.0 L V8's, whose intake at the old place ran into
        // the wall (IE-H's figures, in shares of the bore)
        CHECK_NEAR(s.xIn / 0.0825, 0.157, 0.0006);
        CHECK_NEAR(s.xEx / 0.0825, 0.243, 0.0006);
        CHECK_NEAR(of(0.1048, 2, 0.056, 0.041).xIn / 0.1048, 0.208, 0.0006);
        CHECK_NEAR(of(0.1048, 2, 0.056, 0.041).xEx / 0.1048, 0.280, 0.0006);
        CHECK_MSG(said(s) == "VALVES 33.8 / 28.0 mm" && !s.overlap, said(s));
        // the simulator's own shares of the bore, by the count (sim/valvetrain/area.fm, Head::setup)
        const double share[4][2] = { { 0.48, 0.39 }, { 0.37, 0.44 }, { 0.39, 0.33 }, { 0.32, 0.33 } };
        for (int n = 2; n <= 5; ++n)
        {
            s = of(0.100, n, 0.0, 0.0);
            CHECK_NEAR(s.dIn, 0.100 * share[n - 2][0], 1e-7);
            CHECK_NEAR(s.dEx, 0.100 * share[n - 2][1], 1e-7);
            CHECK_MSG(said(s).find(" mm, DERIVED") != std::string::npos, said(s));
        }
        s = of(0.100, 4, 0.038, 0.0);
        CHECK_MSG(said(s) == "VALVES 38.0 / 33.0 mm, DIM: DERIVED" && s.words[1].ink == en::SectionValves::Word::Ink::stated
                      && s.words[3].ink == en::SectionValves::Word::Ink::own, said(s));
        // whatever is stated: inside the bore, and clear of one another whenever the two can be
        for (double in = 0.010; in <= 0.0801; in += 0.005)
            for (double ex = 0.010; ex <= 0.0701; ex += 0.005)
                for (const double bore : { 0.060, 0.086, 0.120 })
                for (int n = 2; n <= 5; ++n)
                {
                    s = of(bore, n, in, ex);
                    const std::string at = std::to_string(n) + " valves, " + std::to_string(in * 1e3) + " / " + std::to_string(ex * 1e3) + " in " + std::to_string(bore * 1e3);
                    CHECK_MSG(s.xIn + 0.5 * s.dIn <= 0.5 * bore + 1e-9 && s.xEx + 0.5 * s.dEx <= 0.5 * bore + 1e-9, at + ": through the wall");
                    const bool clear = s.xIn + s.xEx >= 0.5 * (s.dIn + s.dEx) - 1e-9;
                    const bool fit = std::min(in, bore) + std::min(ex, bore) <= bore + 1e-7;
                    CHECK_MSG(clear == fit, at + ": over one another though they fit");
                    CHECK_MSG(fit || s.overlap, at + ": over one another, not said");
                    // the plug in the gap's middle: as far from one as from the other, and over neither where there is room
                    const double left = s.plug + (s.xIn - 0.5 * s.dIn), right = (s.xEx - 0.5 * s.dEx) - s.plug;
                    CHECK_MSG(std::fabs(left - right) < 1e-12 && (left > -1e-9) == fit, at + ": the plug " + std::to_string(s.plug * 1e3));
                    CHECK_MSG(n > 2 || s.overlap != fit, at + ": said, and they are not");
                }
        // four alike touch in the head at 1 / (1 + sqrt 2) of the bore, clear in this cut as they are: said as the head from below says it
        CHECK(!of(0.100, 4, 0.0412, 0.0412).overlap);
        s = of(0.100, 4, 0.0418, 0.0418);
        CHECK_MSG(s.overlap && said(s) == "VALVES 41.8 / 41.8 mm, OVERLAPPING" && s.words.back().ink == en::SectionValves::Word::Ink::doubt, said(s));
        s = of(0.060, 2, 0.078, 0.030);
        CHECK_NEAR(s.dIn, 0.060, 1e-9);   // held at the bore, as the simulator holds it
        CHECK_MSG(said(s) == "VALVES 60.0 / 30.0 mm, HELD AT THE BORE" && s.overlap && s.words.back().ink == en::SectionValves::Word::Ink::doubt, said(s));
        s = of(0.060, 2, 0.040, 0.030);
        CHECK_MSG(said(s) == "VALVES 40.0 / 30.0 mm, OVERLAPPING", said(s));
        s = of(0.060, 2, 0.030, 0.068);
        CHECK_MSG(said(s) == "VALVES 30.0 / 60.0 mm, HELD AT THE BORE", said(s));   // the exhaust's alone too
        // two small intakes and two large exhausts cross in the cut, clear in the head: one gap between them and to each wall
        s = of(0.060, 4, 0.010, 0.040);
        CHECK_NEAR(s.xIn, 0.030 - 0.010 / 3.0 - 0.005, 1e-9);
        CHECK_NEAR(s.xEx, 0.030 - 0.010 / 3.0 - 0.020, 1e-9);
        // the cam dial: the usual sizes, and it says there are none; a document that says nothing of valves: as it was
        s = of(0.086, 4, 0.034, 0.028, 0.0);
        CHECK_NEAR(s.dIn, 0.40 * 0.086, 1e-12);
        CHECK_NEAR(s.xIn, 0.24 * 0.086, 1e-12);
        CHECK_NEAR(s.xEx, 0.25 * 0.086, 1e-12);
        CHECK_NEAR(s.dEx, 0.34 * 0.086, 1e-12);
        CHECK(s.plug == 0.0);   // on the axis, as it was
        CHECK_MSG(said(s) == "NO VALVE SIZES UNDER THE CAM DIAL" && s.words[0].ink == en::SectionValves::Word::Ink::own, said(s));
        std::vector<FieldInfo> bare;
        for (const FieldInfo& f : withValves(demo.doc))
            if (f.path != "valve.valves" && f.path != "valve.model")
                bare.push_back(f);
        s = en::sectionValves(MemoryDoc(bare), 0.086, units);
        CHECK(s.words.empty() && s.dIn == 0.40 * 0.086 && s.dEx == 0.34 * 0.086);
        // nor of a cam dial that is all it names
        bare.clear();
        for (const FieldInfo& f : withValves(demo.doc))
            if (f.path != "valve.valves")
                bare.push_back(f);
        MemoryDoc dial(bare);
        dial.set(dial.find("valve.model"), 0.0);
        CHECK_MSG(en::sectionValves(dial, 0.086, units).words.empty(), said(en::sectionValves(dial, 0.086, units)));
        return 0;
    }

    // The least and the greatest x (px) of what is drawn in `ink` in the section: its widest filled box, which a valve's head
    // is, or every segment together, as the spark's burst. None: 0, 0.
    std::pair<float, float> across(funkgui::HeadlessHost& host, const funkgui::Rect& section, funkgui::Col ink, funkgui::PrimKind kind)
    {
        const std::uint32_t packed = static_cast<std::uint32_t>(ink.r) | static_cast<std::uint32_t>(ink.g) << 8
                                   | static_cast<std::uint32_t>(ink.b) << 16 | 0xFF000000u;
        std::pair<float, float> x{ 0.0f, 0.0f };
        for (const funkgui::Prim& p : TEE_DRAW(host).prims)
            if (static_cast<int>(p.d2[2] + 0.5f) == static_cast<int>(kind) && p.c0 == packed && section.contains({ p.x0, p.y0 }))
            {
                if (x.second == 0.0f || (kind == funkgui::PrimKind::rrect && p.x1 - p.x0 > x.second - x.first))
                    x = { p.x0, p.x1 };
                else if (kind == funkgui::PrimKind::segment)
                    x = { std::min(x.first, p.x0), std::max(x.second, p.x1) };
            }
        return x;
    }
    float headWidth(funkgui::HeadlessHost& host, const funkgui::Rect& section, funkgui::Col ink)
    {
        const std::pair<float, float> x = across(host, section, ink, funkgui::PrimKind::rrect);
        return x.second - x.first;
    }

    // The words written in `ink` in the section, over the line of sizes left out: their box. None: empty.
    funkgui::Rect words(funkgui::HeadlessHost& host, const funkgui::Rect& section, funkgui::Col ink)
    {
        const std::uint32_t packed = static_cast<std::uint32_t>(ink.r) | static_cast<std::uint32_t>(ink.g) << 8
                                   | static_cast<std::uint32_t>(ink.b) << 16 | 0xFF000000u;
        float x0 = 1e9f, y0 = 1e9f, x1 = 0.0f, y1 = 0.0f;
        for (const funkgui::Prim& p : TEE_DRAW(host).prims)
            if (static_cast<int>(p.d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::text) && p.c0 == packed && section.contains({ p.x0, p.y0 })
                && p.y0 > section.y + 92.0f && p.y0 < section.y + 0.6f * section.h)
            {
                x0 = std::min(x0, p.x0);
                y0 = std::min(y0, p.y0);
                x1 = std::max(x1, p.x1);
                y1 = std::max(y1, p.y1);
            }
        return x1 > 0.0f ? funkgui::Rect{ x0, y0, x1 - x0, y1 - y0 } : funkgui::Rect{};
    }

    VIEW_TEST(testSectionValvesDrawn, "engine.section.drawn")
    {
        for (const tee::ui::WorkspaceFactory make : { &tee::ui::makeEngineWorkspace, &tee::ui::makeEnginePilotWorkspace })
            for (const FrameSize size : { FrameSize::smallest, FrameSize::large })
                for (int theme = 0; theme < 2; ++theme)
                {
                    tee::ui::DemoRig demo;
                    MemoryDoc doc(withValves(demo.doc));
                    tee::ui::WorkspaceContext ctx{ doc, demo.engine, demo.engine, demo.engine, demo.units, demo.selection, demo.app };
                    auto ws = make(ctx);
                    funkgui::HeadlessHost host(*ws, theme, 1.0f);
                    const int w = size == FrameSize::smallest ? 1100 : 1600, h = size == FrameSize::smallest ? 700 : 1000;
                    host.resize(w, h);
                    ws->place(tee::ui::AppFrame::stageFor(w, h));
                    host.tick(60);
                    const auto set = [&](const char* p, double v) { doc.set(doc.find(p), v); host.tick(2); };
                    const funkgui::Rect section = tee::ui::enginePanels(*ws)[1];
                    const tee::ui::look::Palette p = tee::ui::look::Palette::of(funkgui::Theme::byIndex(theme));
                    const std::string tag = std::string(make == &tee::ui::makeEngineWorkspace ? "today" : "pilot") + ", " + std::to_string(w) + ", theme " + std::to_string(theme);
                    const auto faults = [&](const char* what) {
                        const std::string why = tee::test::u2::textFaults(TEE_DRAW(host), ws->stage(), tee::ui::enginePanels(*ws));
                        CHECK_MSG(why.empty(), tag + ", " + what + ": " + why);
                    };
                    // the heads are as wide as the build says, to scale with one another and with the bore
                    set("valve.dIn", 0.045);
                    set("valve.dEx", 0.030);
                    const float in = headWidth(host, section, p.cold), ex = headWidth(host, section, p.hot);
                    CHECK_MSG(ex > 5.0f && std::fabs(in / ex - 1.5f) < 0.12f, tag + ": " + std::to_string(in) + " and " + std::to_string(ex) + " px");
                    set("valve.dEx", 0.036);
                    CHECK_MSG(headWidth(host, section, p.hot) > ex + 2.0f && std::fabs(headWidth(host, section, p.cold) - in) < 0.01f, tag + ": the exhaust alone");
                    faults("stated");
                    // the line's inks: a stated size plain, the simulator's own dim, two that cannot stand side by side amber
                    const auto line = [&](funkgui::Col ink) {
                        const std::uint32_t packed = static_cast<std::uint32_t>(ink.r) | static_cast<std::uint32_t>(ink.g) << 8
                                                   | static_cast<std::uint32_t>(ink.b) << 16 | 0xFF000000u;
                        int n = 0;
                        for (const funkgui::Prim& g : TEE_DRAW(host).prims)
                            n += static_cast<int>(g.d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::text) && g.c0 == packed
                                      && section.contains({ g.x0, g.y0 }) && g.y0 > section.y + 62.0f && g.y0 < section.y + 78.0f ? 1 : 0;
                        return n;
                    };
                    CHECK_MSG(line(p.text) == 8 && line(p.dim) == 0 && line(p.warning) == 0, tag + ", stated: " + std::to_string(line(p.text)) + ", " + std::to_string(line(p.dim)));
                    set("valve.dEx", 0.0);
                    CHECK_MSG(line(p.text) == 4 && line(p.dim) == 16, tag + ", one: " + std::to_string(line(p.text)) + ", " + std::to_string(line(p.dim)));   // "33.5", ", DIM: DERIVED"
                    faults("one derived");
                    set("valve.dIn", 0.0);
                    CHECK_MSG(line(p.text) == 0 && line(p.dim) > 14, tag + ", both: " + std::to_string(line(p.dim)));
                    faults("derived");
                    set("valve.valves", 2);
                    set("valve.dIn", 0.060);
                    set("valve.dEx", 0.060);
                    CHECK_MSG(line(p.warning) == 12, tag + ", overlapping: " + std::to_string(line(p.warning)));   // ", OVERLAPPING"
                    faults("overlapping");
                    // under the line of another cylinder, clear of it and of the drawing
                    demo.selection.select("engine.cylinder[2]");
                    host.tick(2);
                    faults("another cylinder");
                    set("valve.model", 0.0);
                    CHECK_MSG(line(p.dim) == 27 && line(p.text) == 0 && line(p.warning) == 0, tag + ", the cam dial: " + std::to_string(line(p.dim)));
                    faults("the cam dial");
                    CHECK(demo.units.choose(Quantity::length, "in"));
                    set("valve.model", 1.0);
                    faults("inches");
                    // the person's unit alone moves the line, with nothing in the build moved
                    CHECK(demo.units.choose(Quantity::length, "mm"));
                    host.tick(2);
                    const std::uint64_t alone = funkgui::fingerprint(TEE_DRAW(host)).text;
                    set("valve.model", 0.0);
                    set("valve.model", 1.0);
                    CHECK_MSG(funkgui::fingerprint(TEE_DRAW(host)).text == alone, tag + ": the line stays in the old unit");
                    // the spark, at its instant: midway between the two heads, where the plug is
                    set("valve.dIn", 0.045);
                    set("valve.dEx", 0.030);
                    std::pair<float, float> burst;
                    for (int deg = 0; deg < 720 && burst.second == 0.0f; deg += 5)
                    {
                        demo.engine.set("engine.crank", deg);
                        host.tick(1);
                        burst = across(host, section, p.warning, funkgui::PrimKind::segment);
                    }
                    const float gap0 = across(host, section, p.cold, funkgui::PrimKind::rrect).second, gap1 = across(host, section, p.hot, funkgui::PrimKind::rrect).first;
                    CHECK_MSG(burst.second > 0.0f && std::fabs(0.5f * (burst.first + burst.second) - 0.5f * (gap0 + gap1)) < 0.6f,
                              tag + ": the spark " + std::to_string(burst.first) + " to " + std::to_string(burst.second) + ", the gap " + std::to_string(gap0) + " to " + std::to_string(gap1));
                    const funkgui::Rect spark = words(host, section, p.warning);   // its word beside it
                    const float right = spark.x - 0.5f * (gap0 + gap1);
                    CHECK_MSG(spark.w > 0.0f && std::fabs(right - 5.5f) < 1.5f, tag + ": SPARK " + std::to_string(right) + " px right of the plug");
                    // each valve's name is in its port only where the head leaves it room, and over the cams with the widest
                    for (const bool intake : { true, false })
                    {
                        float over = 0.0f;
                        for (const double d : { 0.060, 0.054, 0.048, 0.042, 0.036, 0.030, 0.020, 0.014 })
                        {
                            set("valve.dIn", intake ? d : 0.020);
                            set("valve.dEx", intake ? 0.020 : d);
                            const funkgui::Rect name = words(host, section, intake ? p.cold : p.hot);
                            const std::pair<float, float> head = across(host, section, intake ? p.cold : p.hot, funkgui::PrimKind::rrect);
                            over = d == 0.060 ? name.y : over;
                            const bool inPort = name.y > over + 20.0f;
                            const std::string at = tag + ", " + (intake ? "INTAKE at " : "EXHAUST at ") + std::to_string(d * 1e3);
                            CHECK_MSG(!inPort || (intake ? name.x + name.w < head.first + 1.0f : name.x > head.second - 1.0f), at + ": over its head");
                            // (today's drawing on a large window has ports tall enough to write in)
                            if (d == 0.014 && make == &tee::ui::makeEngineWorkspace && size == FrameSize::large)
                                CHECK_MSG(inPort, at + ": not in its port, with room there");
                        }
                    }
                    // a two-stroke has no such valves: the same stage as with a document that says nothing of them, another cylinder's words up
                    std::vector<FieldInfo> bare;
                    for (int i = 0; i < doc.count(); ++i)
                        if (doc.info(i).path != "valve.dIn" && doc.info(i).path != "valve.dEx" && doc.info(i).path != "valve.valves")
                            bare.push_back(doc.info(i));
                    funkgui::Fingerprint seen[2];
                    for (int k = 0; k < 2; ++k)
                    {
                        tee::ui::DemoRig own;
                        MemoryDoc d(k == 0 ? withValves(own.doc) : bare);
                        d.set(d.find("engine.cycle"), 1.0);
                        d.set(d.find("valve.model"), 0.0);   // (the one case with words for them)
                        own.selection.select("engine.cylinder[2]");
                        tee::ui::WorkspaceContext c{ d, own.engine, own.engine, own.engine, own.units, own.selection, own.app };
                        auto two = make(c);
                        funkgui::HeadlessHost h2(*two, theme, 1.0f);
                        h2.resize(w, h);
                        two->place(tee::ui::AppFrame::stageFor(w, h));
                        h2.tick(5);
                        seen[k] = funkgui::fingerprint(TEE_DRAW(h2));
                    }
                    CHECK_MSG(seen[0].text == seen[1].text && seen[0].geometry == seen[1].geometry, tag + ": a two-stroke's section changed by its valves' sizes");
                }
        return 0;
    }
}
