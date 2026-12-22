// ui/kit/gui/Items.h: from TestingPlayground, Source/editor/Items.h at 47bac40327ed9e8e59928500de9f3beb63fe8636 (ui/kit/SEED.tsv); what was changed: docs/ui-kit.md.
// Source/editor/Items.h: what the Panel is made of (Panel.cpp, ChatItems.cpp): an Item is one control or view, which
// the Panel ticks, draws, hit-tests, focuses and feeds input to; and the small text helpers they share.
#pragma once

#include "kit/gui/EditCommand.h"

#include <funkgui/a11y/A11yItem.h>
#include <funkgui/canvas/Canvas.h>
#include <funkgui/core/Geometry.h>
#include <funkgui/core/Theme.h>
#include <funkgui/core/TypeScale.h>
#include <funkgui/panel/HostServices.h>
#include <funkgui/panel/Input.h>
#include <funkgui/params/GestureController.h>

#include <algorithm>
#include <array>
#include <bit>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

namespace funkgui
{
    class TextEditor;
}

namespace tee::ui
{
    class Item
    {
    public:
        virtual ~Item() = default;

        virtual void tick(float dt, bool hovered, bool focused, funkgui::Point pointer) = 0;
        virtual void draw(funkgui::Canvas&, const funkgui::Theme&, bool focusRing) const = 0;
        virtual bool contains(funkgui::Point) const = 0;
        virtual funkgui::Cursor cursorAt(funkgui::Point) const { return funkgui::Cursor::normal; }
        virtual void pointerMove(const funkgui::PointerEvent&) {}
        virtual void pointerExit() {}
        virtual void pointerDown(const funkgui::PointerEvent&, funkgui::GestureController&, funkgui::HostServices&) = 0;
        virtual void pointerDrag(const funkgui::PointerEvent&, funkgui::GestureController&) {}
        virtual void pointerUp(const funkgui::PointerEvent&, funkgui::GestureController&) {}
        virtual void doubleClick(const funkgui::PointerEvent&, funkgui::GestureController&) {}
        virtual bool wheel(const funkgui::WheelEvent&, funkgui::GestureController&, double /*nowSec*/) { return false; }
        // A trackpad's pinch over it (Panel::magnify sends it to the item under the pointer): true when used.
        virtual bool magnify(const funkgui::MagnifyEvent&) { return false; }
        // A press of the middle button at a point: it reaches only an item that says true here (with its drag, its
        // release and its double-click); everywhere else it does nothing (FunkGui delivered it as a left press until
        // F1). The right button is a popup press and goes everywhere, as before.
        virtual bool takesButtons(funkgui::Point) const { return false; }
        virtual bool key(const funkgui::KeyEvent&, funkgui::GestureController&) { return false; }
        // FG4: a key let go (Panel::keyUp, FunkGui 0.29.0: the desktop hosts and EditorHost send it; HeadlessHost and
        // WebHost never do). The Panel hands each release to every item, focused or not, so that what a key's press
        // holds is let go even when the focus has moved since.
        virtual void keyUp(const funkgui::KeyEvent&, funkgui::GestureController&) {}
        // FG4 (REV's finding 12): whether its host sends key releases (the Panel's option, told before each key), and
        // the keyboard lost by the Panel (the window's focus lost, minimised, hidden: Panel keysLost()): every hold a
        // key made ends at once.
        virtual void setKeyReleases(bool) {}
        virtual void keysLost() {}
        // The focus just given (focusChanged(true)) came from a Tab, step 1, or a Shift+Tab, step -1: an item with stops of
        // its own begins at its last one when it is entered backwards.
        virtual void focusCame(int /*step*/) {}
        virtual void accessibility(std::vector<funkgui::A11yItem>&) const = 0;
        virtual bool a11yAction(uint32_t id, funkgui::A11yAction, double value, funkgui::GestureController&) = 0;
        virtual void specLine(char* out, std::size_t n) const = 0;
        virtual bool settled() const { return true; }
        // What draw() reads that may change with no input to the Panel, no motion of the item's own (settled()) and no
        // change the Panel makes and marks: a parameter's value (a host's automation, Claude, a preset), a field the
        // program writes, a label or a state read through a callback. The Panel mixes every shown item's key each tick
        // and draws again when the mix moves (Panel::needsDraw, FunkGui's unchanged frames). 0, the default, for an
        // item whose picture changes only with those.
        virtual uint64_t drawKey() const { return 0; }
        virtual funkgui::Point centre() const = 0;
        virtual bool shown() const { return true; }      // false: not drawn, no input, no Tab stop
        virtual bool focusable() const { return true; }  // false: no Tab stop (a readout)
        virtual void focusChanged(bool /*focused*/) {}
        // A text field holding the caret: every key is its own first (Tab too), Escape (when it does not use it)
        // leaves it.
        virtual bool takesAllKeys() const { return false; }
        // J2: where its owner puts it and whether it is shown (a widget a .gui element places: GuiPanel::Options::widget;
        // the application's frame). An item that places itself ignores it.
        virtual void setPlace(const funkgui::Rect& /*bounds*/, bool /*shown*/) {}
        // U1: hover help (Tooltip.h): its title and sentence of help and the rect it describes; false: none (the
        // default). A Board shows it after a short rest of the pointer or the keyboard's focus.
        virtual bool help(std::string& /*title*/, std::string& /*body*/, funkgui::Rect& /*anchor*/) const { return false; }
        // U1: a game controller's command (EditCommand.h) while it has the focus: true when taken; false (the default)
        // leaves it to the frame.
        virtual bool edit(EditCommand /*c*/, bool /*fine*/) { return false; }
        // J2: which part of it help() describes now (a row of a list): a change of part is a change of what the pointer
        // rests on, so the help hides and dwells again. 0 for an item that is one thing.
        virtual int helpPart() const { return 0; }
    };

    // A draw key's mix (Item::drawKey, Panel::needsDraw): FNV-1a over what is added, in order.
    struct DrawKey
    {
        uint64_t h = 1469598103934665603ull;
        DrawKey& word(uint64_t v) noexcept
        {
            h ^= v;
            h *= 1099511628211ull;
            return *this;
        }
        template <typename T>
            requires std::is_integral_v<T>
        DrawKey& mix(T v) noexcept
        {
            return word(static_cast<uint64_t>(v));
        }
        DrawKey& mix(float v) noexcept { return word(std::bit_cast<uint32_t>(v)); }
        DrawKey& mix(std::string_view s) noexcept
        {
            for (const char c : s)
                word(static_cast<unsigned char>(c));
            return word(s.size());
        }
        DrawKey& mix(const char* s) noexcept { return mix(std::string_view(s != nullptr ? s : "")); }
        DrawKey& mix(const std::string& s) noexcept { return mix(std::string_view(s)); }
        DrawKey& mix(funkgui::Point p) noexcept { return mix(p.x).mix(p.y); }
        DrawKey& mix(const funkgui::Rect& r) noexcept { return mix(r.x).mix(r.y).mix(r.w).mix(r.h); }
        DrawKey& mix(const funkgui::TextEditor& e) noexcept;   // its text's revision, caret, selection, scroll, focus,
                                                               // decorations and bounds (Items.cpp)
    };

    // Motion with no input to the item (Item::settled): what it shows that something else moves, a host's automation,
    // Claude's or a preset's write, MIDI, a field the program writes (a live= mark, a shader's input). Each tick takes
    // the values it shows (0..1, up to four) or whether it saw one move; it is moving() from the tick that saw a move
    // until kFor seconds of none, so the Panel runs at full rate while it moves (FunkGui's FramePump runs a settled
    // editor at about 12 Hz) and automation points a frame or two apart keep it there. A value's move is a change of
    // more than kStep since the last one counted (smaller ones add up); the first values seen are none.
    class Stirred
    {
    public:
        static constexpr float kFor = 0.25f;             // seconds
        static constexpr float kStep = 1.0e-4f;          // of a value's 0..1

        void tick(float dt, bool moved) noexcept
        {
            quiet_ = moved ? 0.0f : std::min(quiet_ + std::max(dt, 0.0f), kFor);
        }
        void tick(float dt, std::initializer_list<float> values) noexcept
        {
            bool moved = false;
            std::size_t k = 0;
            for (const float v : values)
            {
                if (k == seen_.size())
                    break;
                moved = moved || std::fabs(v - seen_[k]) > kStep;
                ++k;
            }
            if (moved || !primed_)
                std::copy_n(values.begin(), k, seen_.begin());
            tick(dt, moved && primed_);
            primed_ = true;
        }
        bool moving() const noexcept { return quiet_ < kFor; }

    private:
        std::array<float, 4> seen_{};
        bool primed_ = false;
        float quiet_ = kFor;
    };

    inline constexpr funkgui::TextStyle kStatusStyle{ 10.0f, 1.4f, 0.03f, false };

    // U1: whether a dial's value at its default is drawn dim (the seed's look, FunkGui's Dial's) or in the value's ink
    // like any other (the application's inspector: a value is what a person reads). A GuiPanel sets it for the length
    // of its draw() from GuiPanel::Options::dimAtDefault; UI thread only.
    inline bool& dimAtDefault() noexcept
    {
        static bool dim = true;
        return dim;
    }

    // `utf8` as the panel's font draws it: printable ASCII, the common typographic characters as ASCII ("--", "...",
    // "->"), the rest '?' (Items.cpp).
    std::string asciiText(std::string_view utf8);

    inline std::string upper(std::string_view s)
    {
        std::string out(s);
        for (char& c : out)
            c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        return out;
    }

    // The longest prefix of whole "   "-separated fields of `line` that fits in `maxW` px of kMicro.
    inline std::string fitFields(const funkgui::Canvas& c, const char* line, float maxW)
    {
        std::string s = line;
        while (!s.empty() && c.textWidth(s.c_str(), funkgui::type::kMicro) > maxW)
        {
            const std::size_t cut = s.rfind("   ");
            if (cut == std::string::npos)
                return {};
            s.resize(cut);
        }
        return s;
    }

    // `s` cut to `maxW` px of `style`, with an ellipsis when it is cut.
    inline std::string fitText(const funkgui::Canvas& c, std::string s, const funkgui::TextStyle& style, float maxW)
    {
        if (c.textWidth(s.c_str(), style) <= maxW)
            return s;
        while (!s.empty() && c.textWidth((s + "...").c_str(), style) > maxW)
            s.pop_back();
        return s + "...";
    }
}
