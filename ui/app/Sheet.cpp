// ui/app/Sheet.cpp: see Sheet.h. The values are restated here from today's palettes (Look.h, kit/widgets/Widget.h,
// kit/gui/Style.h), not read from them, so that SheetTests holds the two to one another: the day the Boards read these
// tokens (the proposal's 6.2), this file is the one definition.
#include "app/Sheet.h"

#include "kit/gui/ProseFace.h"

#include <funkgui/core/TypeScale.h>
#include <funkgui/text/TextFit.h>
#include <funkgui/ui/Color.h>
#include <funkgui/ui/Style.h>

#include <algorithm>
#include <cmath>

namespace tee::ui::sheet
{
    namespace
    {
        namespace fu = funkgui::ui;
        using funkgui::Col;
        using T = const fu::Tokens&;

        constexpr const char* kGroup = "tee";
        constexpr const char* kComponents = "tee-components";

        struct State
        {
            bool installed = false;
            int theme = -1;
            Options options{};
            Options applied{};
        };
        State& state()
        {
            static State s;   // plain data: nothing to destroy after FunkGui's statics
            return s;
        }

        Col c(T t, const char* name) { return t.color(name); }
        float n(T t, const char* name, float fallback = 0.0f) { return t.number(name, fallback); }
        uint16_t face(T t, const char* name) { return static_cast<uint16_t>(std::max(0.0f, n(t, name))); }

        // A text style of the type scale as a rule: px (times `scale`), tracking, weight, tabular.
        void textStyle(fu::Style& st, const funkgui::TextStyle& ts, float scale = 1.0f)
        {
            st.textSize(ts.px * scale).tracking(ts.tracking).fontWeight(ts.weight).tabular(ts.tabular);
        }
        // A label's or a button title's text: spaced capitals (type::kCaption) in the labels' face.
        void labelText(fu::Style& st, T t)
        {
            textStyle(st, funkgui::type::kCaption, n(t, tok::labelScale, 1.0f));
            st.font(face(t, tok::labelFont));
        }

        // ---- the class rules (group "tee") ------------------------------------------------------------------------
        void addClasses(fu::StyleSheet& s)
        {
            fu::RuleGroup g = s.group(kGroup);
            g.clear();
            // Figures stay in the bundled face whatever the labels' (a figure, a gauge, a table: FG5's rule).
            // Line heights: FunkGui sets the bundled face solid (a line as tall as its px); today's GARAGE steps its lines
            // 24 px for an 18-px number, 16 for a label in capitals, a sentence and the notes (GarageWorkspace.cpp's
            // drawDetail and drawCard: y += 24, 16; the notes' 16), so .num-m, .caps, .body and .prose say so. The
            // others keep FunkGui's (today's places for them are not one pitch).
            g.rule(".num-l", [](fu::Style& st, T t) { textStyle(st, funkgui::type::kValueP); st.font(0).textColor(c(t, tok::value)); });
            g.rule(".num-m", [](fu::Style& st, T t)
                   { textStyle(st, funkgui::type::kValueS); st.font(0).lineHeightPx(24.0f).textColor(c(t, tok::value)); });
            g.rule(".num-s", [](fu::Style& st, T t)
                   { textStyle(st, funkgui::TextStyle{ 13.0f, 0.0f, 0.0f, true }); st.font(0).textColor(c(t, tok::value)); });
            g.rule(".unit", [](fu::Style& st, T t) { textStyle(st, funkgui::type::kMicro); st.font(0).textColor(c(t, tok::label)); });
            g.rule(".caps", [](fu::Style& st, T t) { labelText(st, t); st.lineHeightPx(16.0f).textColor(c(t, tok::label)); });
            g.rule(".title", [](fu::Style& st, T t)
                   {
                       textStyle(st, funkgui::type::kLatch, n(t, tok::labelScale, 1.0f));
                       st.font(face(t, tok::labelFont)).textColor(c(t, tok::label));
                   });
            g.rule(".body", [](fu::Style& st, T t)
                   {
                       st.textSize(n(t, tok::bodySize, 11.0f)).tracking(n(t, tok::bodyTracking)).fontWeight(n(t, tok::bodyWeight))
                           .tabular(false).font(0).lineHeightPx(16.0f).textColor(c(t, tok::text));
                   });
            // After .body, so that an element of both is prose (a later rule wins at equal specificity).
            g.rule(".prose", [](fu::Style& st, T t)
                   {
                       st.textSize(n(t, tok::bodySize, 11.0f) * n(t, tok::proseScale, 1.0f)).tracking(0.0f)
                           .fontWeight(n(t, tok::bodyWeight)).tabular(false).font(face(t, tok::proseFont)).lineHeightPx(16.0f)
                           .textColor(c(t, tok::text));
                   });
        }

        // ---- FunkGui's components dressed as today's kit widgets (group "tee-components") ---------------------------
        // Button (kit/widgets/Basic.cpp Button::draw): the face, an edge, the title in spaced capitals in `text`, `value`
        // under the pointer; pressed or lit: the accent's dim face and the accent's edge; disabled: the ground and `dim`.
        // TextField (TextField::draw): a 4-px box of the face, its edge `dim` under the pointer, the ground and `text`'s
        // edge while editing; the text in the body style. The ask dialog (app/AskDialog.cpp) and the hover help
        // (kit/gui/Tooltip.cpp) likewise.
        void addComponents(fu::StyleSheet& s)
        {
            fu::RuleGroup g = s.group(kComponents);
            g.clear();
            const auto control = [](fu::Style& st, T t) {
                const float h = n(t, tok::controlHeight, 26.0f);
                st.h(h).px(10).gap(6).rounded(std::min(n(t, tok::radius, 6.0f), h * 0.5f)).bg(c(t, tok::face))
                    .border(1.0f, c(t, tok::edge)).textColor(c(t, tok::text)).shadowNone().opacity(1.0f);
                labelText(st, t);
            };
            g.rule("button", control);
            g.rule("button:hover", [](fu::Style& st, T t) { st.bg(c(t, tok::faceHi)).borderColor(c(t, tok::edge)).textColor(c(t, tok::value)); });
            g.rule("button:active", [](fu::Style& st, T t)
                   { st.bg(c(t, tok::selectedDim)).borderColor(funkgui::mix(c(t, tok::edge), c(t, tok::selected), 0.6f)); });
            g.rule("button:selected, button.on", [](fu::Style& st, T t)
                   { st.bg(c(t, tok::selectedDim)).borderColor(c(t, tok::selected)).textColor(c(t, tok::value)); });
            g.rule("button:disabled", [](fu::Style& st, T t)
                   { st.bg(c(t, "ground")).borderColor(c(t, tok::edge)).textColor(c(t, tok::dim)).opacity(1.0f); });
            g.rule("button:focus-visible", [](fu::Style& st, T t) { st.outline(1.5f, c(t, tok::selected), 2.0f); });

            g.rule("textinput", [](fu::Style& st, T t)
                   {
                       st.h(std::min(24.0f, n(t, tok::controlHeight, 26.0f))).px(7).minW(60).rounded(4).bg(c(t, tok::face))
                           .border(1.0f, c(t, tok::edge)).textColor(c(t, tok::text)).textSize(n(t, tok::bodySize, 11.0f))
                           .tracking(n(t, tok::bodyTracking)).fontWeight(n(t, tok::bodyWeight)).font(0);
                   });
            g.rule("textinput:hover", [](fu::Style& st, T t) { st.borderColor(c(t, tok::dim)); });
            g.rule("textinput:focus", [](fu::Style& st, T t)
                   { st.bg(c(t, "ground")).borderColor(c(t, tok::text)).textColor(c(t, tok::value)); });

            // Tabs as today's row of lit buttons (GARAGE's sort and filter).
            g.rule("tabbar", [](fu::Style& st, T t) { st.gap(6).borderB(0.0f, c(t, tok::edge)); });
            g.rule("tab", [control](fu::Style& st, T t) { control(st, t); st.mb(0); });
            g.rule("tab:hover", [](fu::Style& st, T t) { st.bg(c(t, tok::faceHi)).textColor(c(t, tok::value)); });
            g.rule("tab:selected", [](fu::Style& st, T t)
                   { st.bg(c(t, tok::selectedDim)).borderColor(c(t, tok::selected)).textColor(c(t, tok::value)); });
            g.rule("tabpanel").pt(0);

            g.rule("dialog", [](fu::Style& st, T t)
                   {
                       st.p(n(t, tok::pad, 12.0f)).gap(n(t, tok::gap, 10.0f)).rounded(8).bg(c(t, tok::raised))
                           .border(1.5f, c(t, tok::text)).textColor(c(t, tok::text))
                           .shadow(3.0f, 4.0f, 0.0f, funkgui::premix(c(t, "ground"), c(t, tok::faint), 0.6f));
                   });
            g.rule(".dialog-title", [](fu::Style& st, T t)
                   {
                       textStyle(st, funkgui::type::kLatch, n(t, tok::labelScale, 1.0f));
                       st.font(face(t, tok::labelFont)).textColor(c(t, tok::value));
                   });
            g.rule(".dialog-body", [](fu::Style& st, T t)
                   {
                       st.textSize(n(t, tok::bodySize, 11.0f)).tracking(n(t, tok::bodyTracking)).fontWeight(n(t, tok::bodyWeight))
                           .textColor(c(t, tok::text));
                   });
            g.rule(".dialog-footer").gap(6);

            // The hover help (Tooltip.cpp): the chat's raised face, its card's edge, 5-px corners, 9 px in, the sentence
            // in the prose face at 12 px (scaled to the bundled face's x-height), weight 0.03, solid; no shadow.
            g.rule("tooltip", [](fu::Style& st, T t)
                   {
                       st.px(9).py(6).rounded(5).bg(c(t, tok::chatRaised)).border(1.0f, c(t, tok::cardEdge))
                           .textColor(c(t, "ink100")).textSize(12.0f * n(t, tok::proseScale, 1.0f)).tracking(0.0f)
                           .fontWeight(0.03f).font(face(t, tok::proseFont)).shadowNone().maxW(320);
                   });
        }

        void apply()
        {
            State& s = state();
            fu::StyleSheet& g = fu::StyleSheet::global();
            if (s.options.look == ComponentLook::ours)
            {
                if (!s.installed || s.applied.look != ComponentLook::ours)
                    addComponents(g);
            }
            else
                g.group(kComponents).clear();
            g.setTokens(tokens(funkgui::Theme::byIndex(s.theme), s.options));
            s.applied = s.options;
            s.installed = true;
        }
    }

    fu::Tokens tokens(const funkgui::Theme& th, Options o)
    {
        // The polarity as each palette tests it today (proposal 6.3): Look.h's luminance; Widget.h's channel sum for
        // `error`; Style.h's red channel for the chat's. On the two themes the three agree.
        const float lum = 0.2126f * static_cast<float>(th.ground.r) + 0.7152f * static_cast<float>(th.ground.g)
                        + 0.0722f * static_cast<float>(th.ground.b);
        const bool dark = lum < 128.0f;
        const bool light = th.ground.r + th.ground.g + th.ground.b > 3 * 128;
        const bool chatDark = th.ground.r < 128;
        constexpr Col white{ 255, 255, 255, 255 }, black{ 0, 0, 0, 255 };
        using funkgui::mix;
        using funkgui::premix;

        fu::Tokens t;
        // look::Palette (Look.h:55-82)
        t.set(tok::panel, premix(th.ground, th.ink16, 0.35f));
        t.set(tok::raised, premix(th.ground, th.ink16, 0.75f));
        t.set(tok::grid, premix(th.ground, th.ink16, 0.6f));
        t.set(tok::edge, th.ink16).set(tok::faint, th.ink16);
        t.set(tok::value, th.ink100).set(tok::text, th.ink70).set(tok::label, th.ink52).set(tok::dim, th.ink32);
        t.set(tok::selected, th.accent).set(tok::selectedDim, th.accentDim);
        if (dark)
            t.set(tok::cold, Col{ 0x5A, 0xA9, 0xE6 }).set(tok::hot, Col{ 0xEE, 0x6B, 0x3B }).set(tok::hotter, Col{ 0xE5, 0x48, 0x4D })
                .set(tok::ok, Col{ 0x5B, 0xC2, 0x7A }).set(tok::warning, Col{ 0xF2, 0xB3, 0x3D });
        else
            t.set(tok::cold, Col{ 0x1F, 0x6F, 0xB2 }).set(tok::hot, Col{ 0xC8, 0x51, 0x2A }).set(tok::hotter, Col{ 0xB3, 0x2D, 0x2E })
                .set(tok::ok, Col{ 0x2E, 0x8B, 0x4E }).set(tok::warning, Col{ 0xA8, 0x6E, 0x05 });
        // Look (Widget.h:36-50)
        t.set(tok::error, light ? Col{ 0xC4, 0x22, 0x3A, 0xFF } : Col{ 0xF2, 0x55, 0x66, 0xFF });
        t.set(tok::face, premix(th.ground, th.ink16, 0.55f)).set(tok::faceHi, premix(th.ground, th.ink16, 1.0f));
        // style::Palette (Style.h:34-57)
        t.set(tok::card, chatDark ? mix(th.ground, th.ink100, 0.035f) : mix(th.ground, white, 0.62f));
        t.set(tok::cardEdge, chatDark ? mix(th.ground, th.ink100, 0.085f) : mix(th.ground, th.ink100, 0.11f));
        t.set(tok::bubble, chatDark ? mix(th.ground, th.ink100, 0.115f) : mix(th.ground, th.ink100, 0.07f));
        t.set(tok::code, chatDark ? mix(th.ground, black, 0.32f) : mix(th.ground, th.ink100, 0.035f));
        t.set(tok::codeEdge, chatDark ? mix(th.ground, th.ink100, 0.07f) : mix(th.ground, th.ink100, 0.09f));
        t.set(tok::composer, chatDark ? mix(th.ground, th.ink100, 0.07f) : white);
        t.set(tok::composerEdge, chatDark ? mix(th.ground, th.ink100, 0.14f) : mix(th.ground, th.ink100, 0.16f));
        t.set(tok::hover, chatDark ? mix(th.ground, th.ink100, 0.12f) : mix(th.ground, th.ink100, 0.08f));
        t.set(tok::chatRaised, chatDark ? mix(th.ground, th.ink100, 0.055f) : mix(th.ground, white, 0.85f));
        t.set(tok::onAccent, chatDark ? mix(th.ground, black, 0.4f) : white);
        // Numbers (Look.h:123-147; GARAGE's kGap and kButtonH)
        t.set(tok::radius, 6.0f).set(tok::pad, 12.0f).set(tok::gap, 10.0f);
        t.set(tok::hair, 1.0f).set(tok::trace, 1.75f).set(tok::needle, 2.0f);
        t.set(tok::gaugeArc, 2.0f).set(tok::gaugeMajor, 9.0f).set(tok::gaugeMinor, 4.5f).set(tok::gaugeHub, 5.0f);
        t.set(tok::plotGhost, 1.25f).set(tok::plotGhostAlpha, 0.35f).set(tok::plotAreaAlpha, 0.14f);
        t.set(tok::diagramWall, 2.0f).set(tok::diagramPipe, 10.0f).set(tok::diagramJoint, 3.0f).set(tok::diagramRing, 2.0f);
        t.set(tok::bodySize, 11.0f).set(tok::bodyTracking, 0.4f).set(tok::bodyWeight, 0.03f);
        // The faces. The prose face is FG5's (prose::face(): the one loader, so faces load in one order: D-6).
        // A ui fontSize in a loaded face is its em, not TextStyle's px (Style::textStyle(): px = size * size / em), so the
        // scale carries the face's em per px too: a bundled-face size times it draws at style::prose's px exactly.
        const uint16_t prose = prose::face();
        float proseScale = 1.0f;
        if (prose != 0)
        {
            const float em = funkgui::text::metrics(funkgui::TextStyle{ 100.0f, 0.0f, 0.0f, false, prose }).em / 100.0f;
            proseScale = prose::kXHeightRatio * (em > 0.0f && std::isfinite(em) ? em : 1.0f);
        }
        t.set(tok::proseFont, static_cast<float>(prose)).set(tok::proseScale, proseScale);
        const bool inter = o.labels == LabelFace::inter && prose != 0;
        t.set(tok::labelFont, inter ? static_cast<float>(prose) : 0.0f).set(tok::labelScale, inter ? proseScale : 1.0f);
        // FunkGui's component tokens, from ours (only with our look: else FunkGui derives its own, and a View reads
        // FunkGui's controlHeight, 28, through View::tokens()).
        if (o.look == ComponentLook::ours)
        {
            t.set(tok::controlHeight, 26.0f);
            t.set("surface", t.color(tok::face)).set("surfaceHover", t.color(tok::faceHi)).set("surfaceActive", th.accentDim);
            t.set("border", th.ink16).set("borderHover", th.ink16);
            t.set("inputBg", t.color(tok::face)).set("popoverBg", t.color(tok::raised));
            t.set("danger", t.color(tok::error));
            t.set("caret", th.accent).set("selection", th.accentDim).set("placeholder", th.ink32);
        }
        return t;
    }

    void follow(int themeIndex)
    {
        State& s = state();
        themeIndex = std::clamp(themeIndex, 0, funkgui::Theme::kCount - 1);
        if (s.installed && s.theme == themeIndex && s.applied == s.options)
            return;
        s.theme = themeIndex;
        if (!s.installed)
            addClasses(fu::StyleSheet::global());
        apply();
    }

    void setOptions(Options o)
    {
        State& s = state();
        s.options = o;
        if (s.installed)
            apply();
    }

    Options options() { return state().options; }
    bool installed() { return state().installed; }
    int themeIndex() { return state().installed ? state().theme : -1; }

    void uninstall()
    {
        State& s = state();
        fu::StyleSheet& g = fu::StyleSheet::global();
        g.group(kGroup).clear();
        g.group(kComponents).clear();
        g.setTokens(fu::Tokens{});
        s.installed = false;
        s.theme = -1;
        s.applied = Options{};
    }

    const std::vector<Duplicate>& duplicates()
    {
        static const std::vector<Duplicate> all = {
            { tok::error, "Widget.h:49 (#F25566 graphite, #C4223A paper)", "the chat's danger = the theme's signal (Style.h:54)" },
            { tok::face, "premix(ground, ink16, 0.55) (Widget.h:38)", "a region's panel, premix 0.35 (Look.h:56)" },
            { "bodySize / bodyTracking / bodyWeight", "11 / 0.4 / 0.03 (Look.h:122 kBody; Widget.h:58 kWidgetText)",
              "12 / 0 / 0 (Style.h:59 kBody); 12 / 0 / 0.03 (Tooltip.cpp:18)" },
            { tok::controlHeight, "26 (GarageWorkspace.cpp:34 kButtonH)", "FunkGui's default 28; the ask dialog's 30" },
        };
        return all;
    }
}
