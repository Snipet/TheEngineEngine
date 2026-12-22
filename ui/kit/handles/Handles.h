// ui/kit/handles/Handles.h: the handles on a drawing (package IE-2; docs/plan/interactive-editing.md section 3): a part
// is changed by taking hold of it, its number beside it.
//
// One HandleSet a stage: an Item (kit/gui/Items.h) the workspace makes and that lies over its whole stage, holding every
// handle the stage has. It takes a press only on a grip or a number; anywhere else the press is the workspace's, as before.
//
//   In the constructor:  handles_ = &make<HandleSet>(ctx_.doc, ctx_.units);
//                        boreH_ = handles_->add({ .name = "Bore", .x = fieldValue(ctx_.doc, bore) , .pair = strokeH });
//   In layout():         handles_->setPlace(stage, true);
//   Each step():         handles_->place(boreH_, { .grip = { wallX, y }, .xPerPx = 2.0 / k, .number = {...}, ... });
//   While drawing:       if (handles_->held() == boreH_)  the scale is kept, and before(boreH_) is the old outline
//
// WHAT A VIEW SAYS   what a handle changes (one value, or one along x and another along y), and each frame where it is
//                    and how much a pixel is worth there. The view draws the part, and the part as it was (the ghost).
// WHAT THE SET DOES  hit test (the nearest grip), hover, cursor, drag, steps, Shift, limits, the wheel, typing, keys, focus,
//                    undo steps, Escape, Delete, the number and dimension line, words while it moves, accessibility.
//
// THE POINTER. A drag is relative: the value moves by the pointer's travel times what a pixel is worth, so taking hold never
// moves the part. Its gesture opens at the press (so that a Shift pressed before the first move is already the drag's, not
// the driver's clutch; a press that changes nothing leaves no undo step). It lands on round steps of the unit shown (whole
// millimetres; 0.05 in); with Shift the travel is geared ten to one and lands on a tenth of the step. The place where the hand
// lets go counts, whether a move reported it or not. One drag is one step of undo. Escape puts everything back, leaves no step, and
// the rest of that press does nothing. A press that does not move 3 px types the value, as does a press on the number. The wheel
// over a grip or its number steps it, a notch a step (WheelSteps.h: a trackpad's small events add up); a burst is one undo
// step until it rests half a second. A drag brought back to where it began leaves what was there, to the bit.
//
// THE KEYBOARD. Tab goes through the shown handles in the order they were added, and on; Shift+Tab back, entering at the last. Reached by Tab a handle takes the
// keys as a text field does (Item::takesAllKeys), because the arrows and digits are the driver's pedals and gears; Escape
// gives them back. A handle focused by a press does not take them: the engine can still be driven. Left and Right step x, Up and
// Down step y (either pair a handle of one value); Shift: a tenth. Enter types, a digit begins typing with itself; Tab in
// the typing keeps it and goes to the handle's second value, then to the next handle; Delete puts the default back.
//
// TYPING is the inspector's (kit/inspect/ValueEdit.h): in the unit shown or one it names, refused in words and never
// clamped. "86 x 86" (or "86x86", "86 mm x 3.386 in") sets a handle's value and its pair in one step, both or neither.
//
// 0 MEANS THE SIMULATOR'S OWN, where a value says so (HandleValue::derived): the number shown is the size in use, dim, with
// the word DERIVED; a drag starts from it and states it; Delete gives it back.
//
// LIMITS. A stop (Stops) is never passed by a drag, a step or the wheel: the handle stays there, its edge hatched, its reason
// said. A typed value past a stop is refused with the same reason. A doubt is amber words and stops nothing.
//
// Nothing moves that a hand does not move: at rest the set is settled and its draw key stands still. UI thread only.
#pragma once

#include "kit/bind/Fields.h"
#include "kit/bind/Units.h"
#include "kit/inspect/ValueEdit.h"
#include "kit/inspect/WheelSteps.h"
#include "kit/widgets/Widget.h"

#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace tee::ui
{
    // What a value may not pass now, SI, and why ("a valve is used at the bore at most"): beside its field's own range,
    // which always holds. It is asked at every use, so it may follow other fields.
    struct Stops
    {
        double lo = -std::numeric_limits<double>::infinity(), hi = std::numeric_limits<double>::infinity();
        std::string loWhy, hiWhy;
    };

    // One value a handle changes. Usually a field (fieldValue); or one the view works out and writes to several fields (a
    // listed engine's bore: its displacement and its bore over stroke; a cam's seat duration with its 1 mm duration): then
    // `info` says how it reads (label, quantity, range, default, decimals) and `set` writes what it must. `set` is called inside
    // the set's gesture and opens none of its own.
    struct HandleValue
    {
        FieldInfo info;
        std::function<double()> get;                      // SI, as stored (0 where that means derived)
        std::function<void(double si)> set;
        ValueRule accepts;                                // empty: every value in range
        std::function<Stops()> stops;                     // empty: the range alone
        std::function<double()> derived;                  // the size in use while the stored value is 0; empty: 0 is a value
        std::function<void()> toDefault;                  // Delete; empty: set(info.def)
        double step = 0.0;                                // SI, a plain step before it is made round in the unit shown; 0:
                                                          // by the quantity (length 1 mm, angle 1 deg, ratio 0.1, else a
                                                          // hundredth of the range)

        bool valid() const noexcept { return static_cast<bool>(get) && static_cast<bool>(set); }
    };
    // The field `path` of the document (its range, rule, default and label); not valid() when the document has none, and a
    // handle of it is never shown.
    HandleValue fieldValue(FieldDoc& doc, std::string_view path);

    enum class GripShape : std::uint8_t
    {
        bar,      // across the way it goes: a wall, a mark
        ring,     // both ways: a cam's peak
        tab,      // a small square: a seat mark
        none,     // the number alone (its press types, its drag moves)
    };

    struct HandleDef
    {
        std::string name;                                 // "Bore": said while it moves, and to a screen reader
        HandleValue x, y;                                 // along the screen's x and y; one may be left empty
        std::optional<HandleValue> pair;                  // the second number of "86 x 86"; empty: y, when both are there
        // For a typed pair whose limits hang on both numbers (a listed engine's bore over stroke), both optional. pairRefused:
        // "" when the two may stand together, else why not; it is asked before anything is written and takes the place of the
        // two values' own `stops` (their ranges and rules still hold). setPair: writes both at once, inside the set's gesture;
        // empty: the two `set`s in turn.
        std::function<std::string(double si, double pairSi)> pairRefused;
        std::function<void(double si, double pairSi)> setPair;
        GripShape grip = GripShape::bar;
        // Another way to read the pointer, for a round or a geared drag (a crank pin about its circle; compression by the
        // clearance): the value (SI) for the pointer now, from the value and the pointer when it was taken. It drives x (y when
        // x is empty), and xPerPx is not used. Shift, steps and limits hold as for the rest.
        std::function<double(double from, funkgui::Point taken, funkgui::Point now)> read;
        std::function<std::string()> doubt;               // amber words now; "" none
        std::function<void()> taken;                      // a press or a Tab took it (the view selects the part)
        // Lines under the name and value while it is held: what else follows ({ "Size", "2.00 L" }).
        std::function<std::vector<std::pair<std::string, std::string>>()> readout;
    };

    // Where a handle is now, in window px. What a pixel is worth is signed: the wall at the right of a bore that is drawn k px
    // a metre is 2 / k along x (both walls move), a stroke's bottom mark 1 / k along y.
    struct HandlePlace
    {
        funkgui::Point grip{};
        double xPerPx = 0.0, yPerPx = 0.0;                // SI a px
        bool shown = true;
        bool fixed = false;                               // its dimension and number are drawn and nothing takes it: no grip, no
                                                          // press, no key, no Tab; read aloud as text
        bool lit = false;                                 // drawn in the accent though not touched (a selected part's)
        // The number's place (its box's centre); its box is as wide as its text. No number: numberShown false.
        funkgui::Point number{};
        bool numberShown = true;
        // A dimension: a thin line with arrows between two points, always drawn; the number lies on it. a == b: none. The
        // witness lines run from `fromA` and `fromB` to its ends (equal to a and b: none).
        funkgui::Point a{}, b{}, fromA{}, fromB{};
        // Which way the words while it is held go from the grip: they keep to the stage.
        int wordsSide = 1;                                // 1 right, -1 left
    };

    class HandleSet final : public Widget
    {
    public:
        static constexpr int kMost = 31;                  // two accessibility ids each, of an item's 64
        static constexpr float kReach = 11.0f;            // px from a grip's edge a press still takes it
        static constexpr float kTakes = 3.0f;             // px the pointer moves before a press is a drag

        // `doc` outlives the set (a stage's document outlives the frame).
        HandleSet(uint32_t id, FieldDoc& doc, const Units& units);
        // Gone with a drag or a burst open (its page remade under it), it ends the gesture it began: what was done is a step.
        ~HandleSet() override;

        // A handle, its index (Tab's order). -1 past kMost, or when neither value is valid.
        int add(HandleDef def);
        void place(int handle, const HandlePlace& where); // every step(); a handle never placed is not shown
        int count() const noexcept;

        // ---- what a view draws by ------------------------------------------------------------------------------------------
        int held() const noexcept;                        // the handle a drag holds, -1: none. While there is one the view keeps
                                                          // its scale, whatever the values say
        int busy() const noexcept;                        // held(), else the handle a burst of the wheel or the arrows is open on
                                                          // (until its half second of rest), -1: none
        double before(int handle, bool y = false) const;  // the value (the size in use) when the drag began: the ghost's; NaN
                                                          // when it is not held
        int hot() const noexcept;                         // held, else under the pointer, else focused by the keyboard; -1

        // ---- for tests and probes --------------------------------------------------------------------------------------------
        int focused() const noexcept;
        bool typing() const noexcept;
        const std::string& typed() const noexcept;
        std::string said() const;                         // the refusal or limit as it is said now, "" none
        std::string doubted(int handle) const;            // its doubt as it is said now, "" none
        std::string numberText(int handle) const;         // "86.0 mm"; "33.0 mm" with derivedNow() when it is the simulator's
        bool derivedNow(int handle, bool y = false) const;
        funkgui::Rect gripRect(int handle) const;
        funkgui::Rect numberRect(int handle) const;
        // The plain and the fine step now, SI: round in the unit shown.
        double stepOf(int handle, bool fine, bool y = false) const;

        // Item
        bool contains(funkgui::Point p) const override;   // a grip or a number, never the drawing between
        funkgui::Point centre() const override;
        void draw(funkgui::Canvas& c, const funkgui::Theme& th, bool focusRing) const override;
        funkgui::Cursor cursorAt(funkgui::Point p) const override;
        void pointerMove(const funkgui::PointerEvent& e) override;
        void pointerExit() override;
        void pointerDown(const funkgui::PointerEvent& e, funkgui::GestureController& g, funkgui::HostServices& h) override;
        void pointerDrag(const funkgui::PointerEvent& e, funkgui::GestureController& g) override;
        void pointerUp(const funkgui::PointerEvent& e, funkgui::GestureController& g) override;
        bool wheel(const funkgui::WheelEvent& e, funkgui::GestureController& g, double now) override;
        bool key(const funkgui::KeyEvent& e, funkgui::GestureController& g) override;
        bool takesAllKeys() const override;               // typing, or a handle reached by Tab
        void keysLost() override;                         // an open burst ends (the focus, the keys and the typing stay: the
                                                          // frame's undo counts on it); a press's end after it is no hand's
        void focusChanged(bool focused) override;
        void focusCame(int step) override;                // by Shift+Tab: at its last handle, and on back through them
        // A game controller's; and undo or redo, whoever has the focus: an open burst ends, so that its step is there for the
        // frame's undo to take (false: the undo itself is the frame's). A drag goes on.
        bool edit(EditCommand cmd, bool fine) override;
        void accessibility(std::vector<funkgui::A11yItem>& out) const override;
        bool a11yAction(uint32_t id, funkgui::A11yAction a, double v, funkgui::GestureController& g) override;
        bool help(std::string& title, std::string& body, funkgui::Rect& anchor) const override;
        int helpPart() const override;
        uint64_t drawKey() const override;
        bool settled() const override;

    protected:
        void step(float dt) override;
        const char* kind() const override { return "handles"; }

    private:
        struct Handle
        {
            HandleDef def;
            HandlePlace at;
            bool placed = false;
        };
        enum class Mode : std::uint8_t { rest, pressed, held, spent };   // spent: put back by Escape, the press not over

        const HandleValue& value(int handle, bool y) const;
        bool has(int handle, bool y) const;
        bool shownNow(int handle) const;
        bool takes(int handle) const;                     // shown, and not fixed
        int at(funkgui::Point p, bool& onNumber) const;
        double inUse(int handle, bool y) const;           // the stored value, or the derived one while it is 0
        // `to` kept off the stops and on the document's rule; false: nothing to write (said why).
        bool write(int handle, bool y, double to);
        double onStep(int handle, bool y, double si, bool fine) const;
        void nudge(int handle, bool y, int dir, bool fine);
        void openBurst(int handle);
        void closeBurst();
        void giveBack(int handle, bool y);                // Delete
        void takeBack();                                  // Escape in a drag
        void beginTyping(int handle, bool y);
        bool keep();                                      // the typed text written; false: refused, the typing stays
        void drawHandle(funkgui::Canvas& c, const Look& l, int i, bool hotNow) const;
        void drawWords(funkgui::Canvas& c, const Look& l, int i) const;
        bool move(int dir);                               // the focus to the next shown handle; false past the end

        FieldDoc& doc_;
        const Units& units_;
        std::vector<Handle> handles_;
        Mode mode_ = Mode::rest;
        int held_ = -1, focus_ = -1, over_ = -1;
        bool keyed_ = false;                              // the focus came by the keyboard
        bool pressNumber_ = false;
        bool tell_ = false;                               // the focus has just come: by Tab (the ring says so) it takes the part
        funkgui::Point taken_{};
        double from_[2]{};                                // what the drag began with, the size in use
        bool moved_ = false;                              // the drag has written something
        double stored_[2]{};                              // and as it was stored (0 where that means derived)
        double rest_[2]{};                                // where it stays within half a step: from_, or what Shift found
        double base_[2]{}, perPx_[2]{};                   // where the gearing was last changed (Shift), and a pixel's worth then
        funkgui::Point anchor_{};
        bool fine_ = false;
        bool lost_ = false;                               // the pointer was taken away: the release to come has no place
        int burst_ = -1;
        float burstRest_ = 0.0f;
        WheelSteps wheel_;
        ValueEdit edit_;
        int typing_ = -1;
        bool typingY_ = false;
        std::string said_;
        int saidOf_ = -1, stopped_ = 0;                   // which handle; -1 at its low stop, 1 at its high one
        bool stoppedY_ = false;
    };
}
