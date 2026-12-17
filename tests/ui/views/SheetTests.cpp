// tests/ui/views/SheetTests.cpp: the shared style sheet (ui/app/Sheet.h, card UI-P1c).
//
//   sheet.tokens    each token equals today's constant, in both themes: computed from the same Theme and compared
//                   with look::Palette's (Look.h), Look's (kit/widgets/Widget.h) and style::Palette's (kit/gui/Style.h)
//                   values, and with Look.h's numbers.
//   sheet.view      a funkgui::ui View under the sheet reads its tokens and its class rules (the names of contract B),
//                   per theme, and each of the two switches does what it says: FunkGui's default component look, and
//                   labels in the prose face.
//   sheet.present   installing the sheet changes no present frame: GARAGE's frame (a kit Board) fingerprints the same
//                   before and after, in both themes.
#include "ViewKit.h"

#include "app/Look.h"
#include "app/Sheet.h"
#include "kit/gui/ProseFace.h"
#include "kit/gui/Style.h"
#include "kit/widgets/Widget.h"
#include "views/garage/GarageWorkspace.h"

#include <funkgui/core/TypeScale.h>
#include <funkgui/ui/Components.h>
#include <funkgui/ui/Ui.h>

#include <cmath>
#include <cstdio>
#include <string>

namespace
{
    using namespace tee::test::views;
    namespace sheet = tee::ui::sheet;
    namespace fu = funkgui::ui;
    using funkgui::Col;

    std::string hex(Col c)
    {
        char b[16];
        std::snprintf(b, sizeof b, "#%02X%02X%02X%02X", c.r, c.g, c.b, c.a);
        return b;
    }
    bool same(Col a, Col b) { return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a; }

#define CHECK_COL(tokens, name, want)                                                                                  \
    CHECK_MSG((tokens).has(name) && same((tokens).color(name), (want)),                                                \
              std::string(name) + " is " + hex((tokens).color(name)) + ", today " + hex(want) + " (" + theme + ")")
#define CHECK_NUM(tokens, name, want)                                                                                  \
    CHECK_MSG((tokens).has(name) && (tokens).number(name, -1.0f) == static_cast<float>(want),                          \
              std::string(name) + " is " + std::to_string((tokens).number(name, -1.0f)) + ", today "                   \
                  + std::to_string(static_cast<float>(want)))

    VIEW_TEST(testSheetTokens, "sheet.tokens")
    {
        for (int i = 0; i < funkgui::Theme::kCount; ++i)
        {
            const funkgui::Theme& th = funkgui::Theme::byIndex(i);
            const std::string theme = funkgui::Theme::name(i);
            const fu::Tokens t = sheet::tokens(th);
            const tee::ui::look::Palette p = tee::ui::look::Palette::of(th);
            const tee::ui::Look w = tee::ui::Look::of(th);
            const tee::ui::style::Palette s = tee::ui::style::palette(th);
            namespace k = sheet::tok;
            // look::Palette
            CHECK_COL(t, k::panel, p.panel);
            CHECK_COL(t, k::raised, p.raised);
            CHECK_COL(t, k::grid, p.grid);
            CHECK_COL(t, k::edge, p.edge);
            CHECK_COL(t, k::faint, p.faint);
            CHECK_COL(t, k::value, p.value);
            CHECK_COL(t, k::text, p.text);
            CHECK_COL(t, k::label, p.label);
            CHECK_COL(t, k::dim, p.dim);
            CHECK_COL(t, k::selected, p.selected);
            CHECK_COL(t, k::selectedDim, p.selectedDim);
            CHECK_COL(t, k::cold, p.cold);
            CHECK_COL(t, k::hot, p.hot);
            CHECK_COL(t, k::hotter, p.hotter);
            CHECK_COL(t, k::ok, p.ok);
            CHECK_COL(t, k::warning, p.warning);
            // Look (the widgets')
            CHECK_COL(t, k::error, w.error);
            CHECK_COL(t, k::face, w.face);
            CHECK_COL(t, k::faceHi, w.faceHi);
            CHECK_COL(t, k::edge, w.edge);
            // style::Palette (the chat's)
            CHECK_COL(t, k::card, s.card);
            CHECK_COL(t, k::cardEdge, s.cardEdge);
            CHECK_COL(t, k::bubble, s.bubble);
            CHECK_COL(t, k::code, s.code);
            CHECK_COL(t, k::codeEdge, s.codeEdge);
            CHECK_COL(t, k::composer, s.composer);
            CHECK_COL(t, k::composerEdge, s.composerEdge);
            CHECK_COL(t, k::hover, s.hover);
            CHECK_COL(t, k::chatRaised, s.raised);
            CHECK_COL(t, k::onAccent, s.onAccent);
            // FunkGui's component tokens, set from ours (the kit's button: face, faceHi, edge; the field likewise)
            CHECK_COL(t, "surface", w.face);
            CHECK_COL(t, "surfaceHover", w.faceHi);
            CHECK_COL(t, "border", w.edge);
            CHECK_COL(t, "inputBg", w.face);
            CHECK_COL(t, "popoverBg", p.raised);
            CHECK_COL(t, "danger", w.error);
            // The theme's own names are the View's theme's, never the sheet's
            CHECK(!t.has("ground") && !t.has("ink16") && !t.has("accent") && !t.has("signal"));
        }
        // Numbers and lengths (Look.h; GARAGE's kGap and kButtonH: GarageWorkspace.cpp:34)
        const fu::Tokens t = sheet::tokens(funkgui::Theme::graphite());
        namespace k = sheet::tok;
        namespace lk = tee::ui::look;
        CHECK_NUM(t, k::radius, lk::kRadius);
        CHECK_NUM(t, k::pad, lk::kPad);
        CHECK_NUM(t, k::gap, 10.0f);
        CHECK_NUM(t, k::controlHeight, 26.0f);
        CHECK_NUM(t, k::hair, lk::kHair);
        CHECK_NUM(t, k::trace, lk::kTrace);
        CHECK_NUM(t, k::needle, lk::kNeedle);
        CHECK_NUM(t, k::gaugeArc, lk::kGauge.arcWidth);
        CHECK_NUM(t, k::gaugeMajor, lk::kGauge.majorTick);
        CHECK_NUM(t, k::gaugeMinor, lk::kGauge.minorTick);
        CHECK_NUM(t, k::gaugeHub, lk::kGauge.hub);
        CHECK_NUM(t, k::plotGhost, lk::kPlot.ghost);
        CHECK_NUM(t, k::plotGhostAlpha, lk::kPlot.ghostAlpha);
        CHECK_NUM(t, k::plotAreaAlpha, lk::kPlot.areaAlpha);
        CHECK_NUM(t, k::diagramWall, lk::kDiagram.wall);
        CHECK_NUM(t, k::diagramPipe, lk::kDiagram.pipe);
        CHECK_NUM(t, k::diagramJoint, lk::kDiagram.joint);
        CHECK_NUM(t, k::diagramRing, lk::kDiagram.selectRing);
        CHECK_NUM(t, k::bodySize, lk::kBody.px);
        CHECK_NUM(t, k::bodyTracking, lk::kBody.tracking);
        CHECK_NUM(t, k::bodyWeight, lk::kBody.weight);
        CHECK_NUM(t, k::labelFont, 0.0f);
        CHECK_NUM(t, k::labelScale, 1.0f);
        // FunkGui's default look: none of its component tokens is ours
        const fu::Tokens d = sheet::tokens(funkgui::Theme::graphite(), { sheet::ComponentLook::funkgui, sheet::LabelFace::bundled });
        CHECK(!d.has("surface") && !d.has("border") && !d.has("inputBg") && !d.has("danger"));
        CHECK(sheet::duplicates().size() == 4);
        return 0;
    }

    // A small View with an element of each class and the components the pilot uses.
    class Probe final : public fu::View
    {
    public:
        fu::Element build(fu::BuildContext& cx) override
        {
            using namespace fu;
            return div().id("root").sizeFull().flex().flexCol().gap(4).p(8)
                .child(text("128").id("numl").cls(sheet::cls::numL))
                .child(text("64").id("numm").cls(sheet::cls::numM))
                .child(text("32").id("nums").cls(sheet::cls::numS))
                .child(text("KW").id("unit").cls(sheet::cls::unit))
                .child(text("POWER").id("caps").cls(sheet::cls::caps))
                .child(text("BUILDS").id("title").cls(sheet::cls::title))
                .child(text("A sentence.").id("body").cls(sheet::cls::body))
                .child(text("A note, in prose.").id("prose").cls(sheet::cls::body).cls(sheet::cls::prose))
                .child(textArea(cx, "notes", notes, [this](const std::string& v) { notes = v; }).id("notes").cls(sheet::cls::prose))
                .child(button("LOAD BUILD").id("load").tooltip("Load this build in place of the one you have."))
                .child(textInput(cx, "search", query, [this](const std::string& v) { query = v; }))
                .child(div().id("panel").h(10).bg(cx.tokens().color(sheet::tok::panel)));
        }
        std::string query, notes = "Long-tube headers.";
    };

    const fu::Style& styleOf(Probe& v, const char* id)
    {
        static const fu::Style none{};
        const fu::Style* s = v.computedStyle(id);
        return s != nullptr ? *s : none;
    }

    VIEW_TEST(testSheetView, "sheet.view")
    {
        sheet::uninstall();
        sheet::setOptions({});
        for (int i = 0; i < funkgui::Theme::kCount; ++i)
        {
            sheet::follow(i);
            CHECK(sheet::installed() && sheet::themeIndex() == i);
            const funkgui::Theme& th = funkgui::Theme::byIndex(i);
            const tee::ui::look::Palette p = tee::ui::look::Palette::of(th);
            const tee::ui::Look w = tee::ui::Look::of(th);
            Probe v;
            funkgui::HeadlessHost host(v, i, 2.0f);
            host.resize(400, 400);
            host.settle();
            const funkgui::PrimList& frame = TEE_DRAW(host);
            // the tokens reach build(), from the theme the View is drawn in
            CHECK(same(v.tokens().color(sheet::tok::panel), p.panel));
            CHECK(same(styleOf(v, "panel").visual.background, p.panel));
            // the class rules: today's sizes, tracking, weight, tabular, ink
            const auto ts = [&](const char* id) { return styleOf(v, id).text; };
            CHECK(ts("numl").fontSize == 24.0f && ts("numl").tabularNums && same(ts("numl").color, p.value));
            CHECK(ts("numm").fontSize == 18.0f && ts("numm").tabularNums);
            CHECK(ts("nums").fontSize == 13.0f && ts("nums").tabularNums);
            CHECK(ts("unit").fontSize == funkgui::type::kMicro.px && ts("unit").letterSpacing == funkgui::type::kMicro.tracking
                  && same(ts("unit").color, p.label));
            CHECK(ts("caps").fontSize == 10.0f && ts("caps").letterSpacing == 2.0f && ts("caps").fontWeight == 0.03f
                  && ts("caps").fontId == 0 && same(ts("caps").color, p.label));
            CHECK(ts("title").fontSize == 13.0f && ts("title").letterSpacing == 2.0f && ts("title").fontWeight == 0.05f);
            CHECK(ts("body").fontSize == 11.0f && ts("body").letterSpacing == 0.4f && ts("body").fontWeight == 0.03f
                  && same(ts("body").color, p.text));
            // today's line pitches (GarageWorkspace.cpp: an 18-px number's line 24, a label's, a sentence's, the notes' 16)
            CHECK_MSG(v.bounds("numm").h == 24.0f && v.bounds("caps").h == 16.0f && v.bounds("body").h == 16.0f
                          && v.bounds("prose").h == 16.0f,
                      std::to_string(v.bounds("caps").h) + " " + std::to_string(v.bounds("body").h) + " "
                          + std::to_string(v.bounds("prose").h));
            // prose: drawn as GARAGE's notes are today (GarageWorkspace.cpp: style::prose of the body, set solid)
            const funkgui::TextStyle notesToday = tee::ui::style::prose({ 11.0f, 0.0f, 0.03f, false });
            for (const char* id : { "prose", "notes" })
            {
                const funkgui::TextStyle drawn = styleOf(v, id).textStyle();
                CHECK_MSG(drawn.font == notesToday.font && std::fabs(drawn.px - notesToday.px) < 0.01f && drawn.tracking == 0.0f
                              && drawn.weight == 0.03f,
                          std::string(id) + ": px " + std::to_string(drawn.px) + " font " + std::to_string(drawn.font) + ", today px "
                              + std::to_string(notesToday.px) + " font " + std::to_string(notesToday.font));
            }
            // the components dressed as the kit's: the button's height, face, edge, title in spaced capitals
            const fu::Style& b = styleOf(v, "load");
            CHECK_MSG(v.bounds("load").h == 26.0f, std::to_string(v.bounds("load").h));
            CHECK(same(b.visual.background, w.face) && same(b.visual.borderColor.top, w.edge));
            CHECK(b.text.fontSize == 10.0f && b.text.letterSpacing == 2.0f && same(b.text.color, w.text));
            CHECK(same(styleOf(v, "search").visual.background, w.face));
            CHECK(frame.rejected == 0);
            // the hover help (FunkGui's tooltip()) dressed as Tooltip.cpp's: its sentence in the prose face, at 12 px
            const std::size_t runsBefore = frame.textRuns.size();   // the prose elements' runs
            const funkgui::Rect lb = v.bounds("load");
            host.moveTo(lb.centreX(), lb.centreY(), 2);
            host.tick(60);
            const funkgui::PrimList& helped = TEE_DRAW(host);
            const uint16_t prose = tee::ui::prose::face();
            CHECK(prose != 0 && helped.textRuns.size() == runsBefore + 1 && helped.textRuns.back().font == prose);
        }

        // Switch 1: FunkGui's default component look (the sheet's component rules off; the class rules stay).
        sheet::follow(0);
        sheet::setOptions({ sheet::ComponentLook::funkgui, sheet::LabelFace::bundled });
        {
            Probe v;
            funkgui::HeadlessHost host(v, 0, 2.0f);
            host.resize(400, 400);
            host.settle();
            TEE_DRAW(host);
            CHECK_MSG(v.bounds("load").h == 28.0f, std::to_string(v.bounds("load").h));   // FunkGui's controlHeight
            CHECK(styleOf(v, "load").text.letterSpacing == 0.0f);
            CHECK(styleOf(v, "caps").text.letterSpacing == 2.0f);   // the class rules stay
        }
        // Switch 2: labels and buttons in the prose face (Inter), at the bundled face's x-height; figures stay.
        sheet::setOptions({ sheet::ComponentLook::ours, sheet::LabelFace::inter });
        {
            Probe v;
            funkgui::HeadlessHost host(v, 0, 2.0f);
            host.resize(400, 400);
            host.settle();
            TEE_DRAW(host);
            const uint16_t inter = tee::ui::prose::face();
            CHECK(inter != 0);
            CHECK(styleOf(v, "caps").text.fontId == inter && styleOf(v, "load").text.fontId == inter);
            // drawn at style::prose's px (the bundled px at Inter's x-height), as the hover help's sentences are
            CHECK_NEAR(styleOf(v, "caps").textStyle().px, tee::ui::style::prose(funkgui::type::kCaption).px, 0.01);
            CHECK_NEAR(styleOf(v, "load").textStyle().px, tee::ui::style::prose(funkgui::type::kCaption).px, 0.01);
            CHECK(styleOf(v, "numl").text.fontId == 0 && styleOf(v, "body").text.fontId == 0);
        }
        sheet::setOptions({});
        sheet::uninstall();
        CHECK(!sheet::installed() && fu::StyleSheet::global().tokens().size() == 0);
        return 0;
    }

    VIEW_TEST(testSheetPresent, "sheet.present")
    {
        sheet::uninstall();
        for (int i = 0; i < funkgui::Theme::kCount; ++i)
        {
            StageRig rig(tee::ui::makeGarageWorkspace, FrameSize::smallest);
            const funkgui::Fingerprint before = funkgui::fingerprint(TEE_DRAW(*rig.host));
            sheet::follow(i);
            rig.settle();
            const funkgui::Fingerprint after = funkgui::fingerprint(TEE_DRAW(*rig.host));
            CHECK(before.geometry == after.geometry && before.text == after.text && before.statics == after.statics && before.texts == after.texts);
            sheet::uninstall();
        }
        return 0;
    }
}
