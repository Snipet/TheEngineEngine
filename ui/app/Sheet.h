// ui/app/Sheet.h: the shared style sheet (phase 2, card UI-P1c; docs/plan/fg-phase2-proposal.md section 6.1): the
// look of a funkgui::ui View as named tokens and class rules, so that a View on a stage (the GARAGE pilot first)
// looks like the kit's Boards beside it. Every value here is TODAY'S constant, computed from the same Theme the same
// way (look::Palette of Look.h, Look of kit/widgets/Widget.h, style::Palette of kit/gui/Style.h); SheetTests holds
// each token to its constant in both themes.
//
// Where: ui/app/, beside Look.h, whose constants it restates, and the frame that installs it; not ui/kit/gui/, which
// the pilot may not change. Installing it changes no present frame: nothing but a funkgui::ui::View reads
// StyleSheet::global(), and the kit's palettes stay as they are (the proposal's 6.2, Boards reading the tokens, is a
// later card).
//
// What it installs, in StyleSheet::global():
//   - its tokens (the sheet owns global()'s token set: setTokens), for the theme of the index it was given: the names
//     of tok:: below, one set per polarity, the derived ones computed once per theme. The theme's own names (ground,
//     ink100 ... ink16, accent, accentDim, signal) are NOT set: each View reads them from its own theme, so a View
//     drawn on the other polarity never mixes the two.
//   - the group "tee": the class rules of cls:: below (text styles), always.
//   - the group "tee-components": rules on FunkGui's component types (button, textinput, tabs/tab, dialog, tooltip)
//     that dress them as today's kit widgets (spaced capitals, our faces, our heights and colours), and FunkGui's
//     component tokens (surface, surfaceHover, surfaceActive, border, borderHover, inputBg, popoverBg, onAccent,
//     danger, caret, selection, placeholder, radius, controlHeight) set from ours. Only with Options::look ours.
//
// The owner's two open questions (proposal section 10) are its two switches, each shown on the contact sheet:
//   Options::look     ours (the default) or funkgui (FunkGui's default component look: "tee-components" cleared and
//                     the component tokens left to FunkGui; the class rules and our colour tokens stay);
//   Options::labels   bundled (the default, as today) or inter: the one token `labelFont` (a face id) that every rule
//                     of a label or a button reads, set to the prose face (kit/gui/ProseFace.h: Inter, FG5's, loaded
//                     by prose::face() alone so that faces load in the one order: finding D-6) with its px scaled by
//                     prose::kXHeightRatio, as style::prose does.
//
// The duplicates the owner settles (question 5) are each ONE token holding today's GARAGE value (duplicates()):
//   error           Widget.h's red (the chat's `danger` is the theme's signal: Style.h)
//   face            a control's face, premix(ground, ink16, 0.55) (Widget.h; a region's `panel` is 0.35: Look.h)
//   bodySize, bodyTracking, bodyWeight   11 / 0.4 / 0.03 (Look.h kBody; Style.h's is 12 / 0 / 0, Tooltip.cpp's 12/0/0.03)
//   controlHeight   26 (GARAGE's kButtonH; FunkGui's default is 28)
//
// What FunkGui's sheet cannot say (reported to the lead as M): a text transform (CSS's text-transform: uppercase).
// Today's kit draws every label and button title in capitals (Widget.h's upper()); a View writes its labels in
// capitals itself (the .caps text and button titles given upper-case), and the sheet cannot do it for it.
//
// Use (once a process, on the message thread; follow() again whenever the theme index may have changed: it does
// nothing when neither the index nor the options moved):
//   tee::ui::sheet::follow(host.themeIndex());
//   ... in a View's build():  text("POWER").cls(tee::ui::sheet::cls::caps)
//                             div().bg(cx.tokens().color(tee::ui::sheet::tok::panel))
#pragma once

#include <funkgui/core/Col.h>
#include <funkgui/core/Theme.h>
#include <funkgui/ui/StyleSheet.h>

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace tee::ui::sheet
{
    // ---- token names (proposal 6.1, by exactly these names) ------------------------------------------------------------
    namespace tok
    {
        // Colours, from the theme (Look.h's look::Palette)
        inline constexpr const char* panel = "panel";             // premix(ground, ink16, 0.35): a region's face
        inline constexpr const char* raised = "raised";           // premix(ground, ink16, 0.75): the current card
        inline constexpr const char* grid = "grid";               // premix(ground, ink16, 0.6): a grid's hairline
        inline constexpr const char* edge = "edge";               // ink16: a region's edge
        inline constexpr const char* faint = "faint";             // ink16: ghosts, tracks
        inline constexpr const char* value = "value";             // ink100: a value
        inline constexpr const char* text = "text";               // ink70: text
        inline constexpr const char* label = "label";             // ink52: labels and units
        inline constexpr const char* dim = "dim";                 // ink32: at rest, absent
        inline constexpr const char* selected = "selected";       // accent
        inline constexpr const char* selectedDim = "selectedDim"; // accentDim
        // Colours by meaning, one value per polarity (Look.h:69-81)
        inline constexpr const char* cold = "cold";
        inline constexpr const char* hot = "hot";
        inline constexpr const char* hotter = "hotter";
        inline constexpr const char* ok = "ok";
        inline constexpr const char* warning = "warning";
        inline constexpr const char* error = "error";             // Widget.h:49 (a duplicate: `signal`)
        // The widgets' (Widget.h's Look)
        inline constexpr const char* face = "face";               // premix(ground, ink16, 0.55) (a duplicate: `panel`)
        inline constexpr const char* faceHi = "faceHi";           // ink16: a control under the pointer
        // The chat's (Style.h's style::Palette; FG5 owns the chat; here so that a View may read them)
        inline constexpr const char* card = "card";
        inline constexpr const char* cardEdge = "cardEdge";
        inline constexpr const char* bubble = "bubble";
        inline constexpr const char* code = "code";
        inline constexpr const char* codeEdge = "codeEdge";
        inline constexpr const char* composer = "composer";
        inline constexpr const char* composerEdge = "composerEdge";
        inline constexpr const char* hover = "hover";
        inline constexpr const char* chatRaised = "chatRaised";   // the chat's raised (a name of its own: Look's is `raised`)
        inline constexpr const char* onAccent = "onAccent";       // also FunkGui's component token of that name
        // Numbers and lengths (logical px)
        inline constexpr const char* radius = "radius";           // 6 (Look.h kRadius; FunkGui's token of that name)
        inline constexpr const char* pad = "pad";                 // 12 (Look.h kPad)
        inline constexpr const char* gap = "gap";                 // 10 (GARAGE's kGap)
        inline constexpr const char* controlHeight = "controlHeight";   // 26 (GARAGE's kButtonH; FunkGui's token: 28
                                                                        // under its default look, from View::tokens())
        inline constexpr const char* hair = "hair";               // 1
        inline constexpr const char* trace = "trace";             // 1.75
        inline constexpr const char* needle = "needle";           // 2
        inline constexpr const char* gaugeArc = "gauge.arc";      // 2
        inline constexpr const char* gaugeMajor = "gauge.major";  // 9
        inline constexpr const char* gaugeMinor = "gauge.minor";  // 4.5
        inline constexpr const char* gaugeHub = "gauge.hub";      // 5
        inline constexpr const char* plotGhost = "plot.ghost";    // 1.25
        inline constexpr const char* plotGhostAlpha = "plot.ghostAlpha";   // 0.35
        inline constexpr const char* plotAreaAlpha = "plot.areaAlpha";     // 0.14
        inline constexpr const char* diagramWall = "diagram.wall";   // 2
        inline constexpr const char* diagramPipe = "diagram.pipe";   // 10
        inline constexpr const char* diagramJoint = "diagram.joint"; // 3
        inline constexpr const char* diagramRing = "diagram.ring";   // 2
        // The body text (a duplicate settled here: Look.h kBody, which Widget.h repeats as kWidgetText)
        inline constexpr const char* bodySize = "bodySize";       // 11
        inline constexpr const char* bodyTracking = "bodyTracking";   // 0.4
        inline constexpr const char* bodyWeight = "bodyWeight";   // 0.03
        // The face of labels and buttons (a face id: 0 the bundled face; Options::labels), and its px scale
        inline constexpr const char* labelFont = "labelFont";
        inline constexpr const char* labelScale = "labelScale";   // a ui fontSize per bundled-face px: 1, or with Inter
                                                                  // what draws at prose::kXHeightRatio px (its em)
        // The face of prose (hover help's sentences: FG5's Inter, as Tooltip.cpp sets them; 0 when it cannot load)
        inline constexpr const char* proseFont = "proseFont";
        inline constexpr const char* proseScale = "proseScale";   // as labelScale, for the prose face (1 with none)
    }

    // ---- class names (proposal 6.1: today's text styles, size, tracking, weight, tabular; with their ink) -----------
    namespace cls
    {
        inline constexpr const char* numL = "num-l";     // 24 px tabular (type::kValueP), `value`
        inline constexpr const char* numM = "num-m";     // 18 px tabular (type::kValueS), `value`, lines 24 px
        inline constexpr const char* numS = "num-s";     // 13 px tabular, `value`
        inline constexpr const char* unit = "unit";      // 10 px (type::kMicro), `label`
        inline constexpr const char* caps = "caps";      // 10 px spaced capitals (type::kCaption), `label`, labelFont,
                                                         // lines 16 px
        inline constexpr const char* title = "title";    // 13 px spaced (type::kLatch), `label`, labelFont
        inline constexpr const char* body = "body";      // bodySize / bodyTracking / bodyWeight, `text`, lines 16 px
        // A sentence of prose (a build's notes, help): the prose face (Inter: proseFont) at the px style::prose gives
        // the body (bodySize at Inter's x-height), set solid (tracking 0), weight bodyWeight, `text`; on a textArea or
        // a textInput too; lines 16 px (the notes' today). Not `.body` with font(): a ui fontSize in a loaded face is
        // its em (about 1.2 x the px).
        inline constexpr const char* prose = "prose";
    }

    // ---- the switches ---------------------------------------------------------------------------------------------------
    enum class ComponentLook : std::uint8_t { ours, funkgui };
    enum class LabelFace : std::uint8_t { bundled, inter };
    struct Options
    {
        ComponentLook look = ComponentLook::ours;
        LabelFace labels = LabelFace::bundled;
        bool operator==(const Options&) const = default;
    };

    // The tokens for a theme: every name of tok:: (the theme's own names not among them), computed from `th` as today's
    // palettes compute them; `o` sets labelFont / labelScale and, with look ours, adds FunkGui's component tokens.
    funkgui::ui::Tokens tokens(const funkgui::Theme& th, Options o = {});

    // Installs the sheet in StyleSheet::global() for the theme of `themeIndex` (funkgui::Theme::byIndex): the rules once,
    // the tokens whenever the index or the options moved. Cheap when nothing moved (two compares).
    void follow(int themeIndex);
    void setOptions(Options o);          // the switches (applied now when installed, else at the first follow())
    Options options();
    bool installed();
    int themeIndex();                    // the index the tokens are for (-1 before the first follow())
    // Removes the groups and the tokens from StyleSheet::global() (a test's, a tool's: back to FunkGui's default).
    void uninstall();

    // The duplicated constants and the one token that settles each (for the handoff and the contact sheet's index).
    struct Duplicate
    {
        std::string token;    // the token, holding today's GARAGE value
        std::string kept;     // where its value comes from
        std::string other;    // the other value(s) of the same meaning today
    };
    const std::vector<Duplicate>& duplicates();
}
