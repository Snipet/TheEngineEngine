// ui/kit/inspect/FieldInspector.h: an inspector's column drawn for a workshop rather than a synthesiser (the owner,
// 25 Nov: "the right-side controls ... are relatively clunky"; the owner chose Rows). One widget, two looks, the same
// behaviour:
//
//   Style::rows    the inspector (RowsPage, the frame's pane): one field a row: its label, its value as a number and
//                  unit, a thin bar of where it sits in its range with a tick at its default; groups fold; a filter
//                  box finds a field by name across the workspace; a mark on each field moved off its default, and
//                  CHANGED shows those alone; on a page of two headings or more, SECTIONS (a list mark between the
//                  two) is a menu of its headings, a pick putting that heading at the top.
//   Style::list    compact rows: the card (setCard): the few fields of a part chosen on the stage, beside it.
//
// Every value: a click on it types it (a number with or without its unit, in the user's units: "86", "86 mm",
// "3.39 in"; a choice by its name or number), Enter keeps it when it is within the field's range and refuses it
// otherwise, saying the range (it is never clamped); a drag sideways scrubs it (240 px the whole travel, Shift ten
// times finer); the wheel nudges it (a hundredth of the travel, Shift a thousandth; a choice or an integer a step);
// a double-click selects the value being typed (J2, 29 Nov: it no longer resets); the changed dot beside a label puts
// the default back on a press (its help says the default), as Delete does on the row. Each edit is one undo step
// (FieldDoc gestures).
//
// Keyboard: the widget is one Tab stop; Up and Down move between fields, Home and End to the first and the last, Enter
// or a digit types the one focused, Left and Right nudge it (a choice: the next or the one before), Space flips a
// switch, Delete puts it to its default, / or Cmd/Ctrl+F goes to the filter, Escape leaves typing or clears the filter.
// Typing a value, Tab keeps it and types the next one (Shift+Tab the one before; past the last it leaves the rows);
// Cmd/Ctrl+A selects the whole text typed, in a value or the filter. In the application the driver's bound keys never
// reach a page at rest (shell/input/Keys.cpp: the arrows, Enter, Space, the digits); a page has them only while it
// types or searches. Hover help: each row's (the field's
// ui::help, and its range and default), keyed by row (Item::helpPart). Accessibility: a list of the rows shown, each a
// slider, a switch or a menu with its value and actions.
//
// A page's other rows (J2, 29 Nov, U2's ENGINE sidebar; Outline.h): a RESULT is a label and a value, read-only, in the
// value's neutral ink (never the accent a note takes); its value wraps under its label when the two do not fit one
// line. Label-less results written one after another are one paragraph: one row, each its own line(s) at the result's
// leading (a sentence a page wrote line by line reads as one, not a row's height apart). An ACTION is a button that
// calls the workspace (setOnAction, with its id): actions written one after another share a row, each an equal share of
// it; the one in force (lit) filled. It is a stop of Up and Down (Left and Right move between the actions of its row),
// pressed by a click (the press and the release on it), Enter or Space, a controller's activate, or its accessibility
// press; its hover help is its help= sentence (with a full stop), as a field's is its ui::help, and an action with none
// says what it does by its label alone. An ABSENT field makes no row; while the filter holds text, a search that finds
// one the page leaves out (and no page shows) answers with its label and the reason, under NOT SHOWN.
#pragma once

#include "kit/bind/Fields.h"
#include "kit/bind/Units.h"
#include "kit/inspect/Outline.h"
#include "kit/inspect/ValueEdit.h"
#include "kit/inspect/WheelSteps.h"
#include "kit/widgets/Widget.h"

#include <funkgui/text/LineEdit.h>

#include <functional>
#include <string>
#include <utility>
#include <vector>

namespace tee::ui
{
    class FieldInspector final : public Widget
    {
    public:
        enum class Style : std::uint8_t { rows, list };
        // The row the wheel counts in: a notch of a notched wheel scrolls three (funkgui::scroll::wheelPx, as every
        // list does); a smooth delta scrolls its own px.
        static constexpr float kWheelRowH = 36.0f;

        // `doc` outlives the inspector (a page's document outlives the frame).
        FieldInspector(uint32_t id, FieldDoc& doc, const Units& units, Style style);
        // Gone with a scrub or a burst open (one notch over a row that remakes the page), it ends the gesture it began.
        ~FieldInspector() override;

        // What it shows: the page's outline; and, while the filter holds text, the fields it searches (the
        // workspace's: every section it shows; none: the outline's own).
        void setOutline(Outline outline);
        const Outline& outline() const noexcept { return outline_; }
        // The outline as shown now (the filter and CHANGED applied; the search's answers for absent fields among it): what
        // a row's `entry` indexes.
        const Outline& shownOutline() const noexcept { return filtered_; }
        void setSearchable(std::vector<int> fields);
        // The card's look (design 3): a title, a frame and a shadow, no filter; `more` names what the column holds.
        void setCard(std::string title, std::string more);
        // A table's row was pressed (the frame opens it on a page of its own).
        void setOnTable(std::function<void(const OutlineEntry&)> f) { onTable_ = std::move(f); }
        // An action was pressed: its entry (its id in `value`).
        void setOnAction(std::function<void(const OutlineEntry&)> f) { onAction_ = std::move(f); }
        // Fields the workspace's other pages leave out in this state (their absent entries), for the search's answer;
        // the page's own are always searched.
        void setAbsent(Outline absent) { absent_ = std::move(absent); }
        // Called after a hand has moved a row's value from where it stood (dragged, wheeled, typed, stepped by the keys, a controller or
        // the accessibility), inside the move's own gesture, with the value it had: what goes along with it is written there, one step
        // of undo. Not after its default is set (IE-3: a bank's angle and its cylinders' revolutions).
        void setOnMoved(std::function<void(int field, double was)> f) { onMoved_ = std::move(f); }

        void setFilter(std::string text);
        void setChangedOnly(bool on);
        void fold(const std::string& heading, bool folded);   // (a heading may start folded: OutlineEntry::folded)
        const std::string& filter() const noexcept { return filter_.buffer; }
        bool changedOnly() const noexcept { return changedOnly_; }

        // How the list stands, for a page that is made again under the hand: stand() of the old one, standAs() on the new,
        // placed as it was. The search, CHANGED and the folds are put back, the focus on its field, and the row under the
        // pointer (else the nearest that is still there) at the height it had. A NOTCH NEVER CHANGES A ROW THE HAND DID NOT GO
        // TO: the wheel writes to the row the pointer moved to or pressed, and to no other that comes under it (the row gone, a
        // search typed, a fold, the focus brought into view): there it scrolls, until the pointer moves. So one who types in the
        // search and then means to wheel moves the pointer first, a pixel is enough. A roll or a swipe that began as a scroll goes
        // on scrolling until it has rested half a second. A list shown where the pointer already lies must be told so (`pointer`,
        // with `under` -1), else its first notch writes. What was being typed, into a value or the search, is typed on where its
        // row is still there; else it is dropped, and writes nothing.
        struct Stand
        {
            funkgui::text::LineEdit filter;                 // the search, its caret too
            bool changedOnly = false;
            std::vector<std::string> folded, opened;
            int focus = -1;                                 // the focused field, -1: none
            std::string action;                             // or the focused action's id
            funkgui::Point pointer{ -1.0f, -1.0f };         // where it was last
            int under = -1;                                 // the field it went to there: the wheel's; -1: none
            std::vector<std::pair<int, float>> seen;        // the fields on screen and their tops, the nearest the pointer first
            bool atTop = false;                             // to stand at its very top, whatever was put in there: said by the page
                                                            // that saw it so, with no hand on it (AppFrame::keepPage)
            float swipeRest = 1.0f;                         // s since the wheel or a swipe scrolled it
            bool searching = false;                         // the keyboard is in the search
            int typed = -1;                                 // the field being typed, -1: none
            ValueEdit edit;                                 // its text
            std::string refusal;                            // and why it was refused
        };
        Stand stand() const;
        void standAs(const Stand& was);

        // For tests and probes: the rows as laid out (in the widget's px, before the scroll), the field focused, the
        // value being typed and what a refusal said.
        struct Row
        {
            enum class Kind : std::uint8_t { heading, field, table, note, empty, result, action, absent };
            Kind kind = Kind::field;
            int entry = -1;                  // in the shown outline (an action row's first)
            int count = 1;                   // an action row's actions, a paragraph's label-less results (entries entry
                                             // .. entry + count - 1)
            int field = -1;
            funkgui::Rect rect{}, value{};   // the row; its value's box (an OPEN chip for a table)
            bool folded = false;
            float said = 0.0f;               // the height its refusal's sentence adds (wrapped, never cut)
        };
        const std::vector<Row>& rows() const noexcept { return rows_; }
        // A field's row on screen (scrolled), its value's box, and whether it is shown now.
        bool fieldRect(int field, funkgui::Rect& row, funkgui::Rect& value) const;
        // Where a row is seen whole and takes a press, in window px: the rows' own area under the pinned search and count,
        // and under the heading pinned at its top while the rows are scrolled (as drawn). A row or a value box is in view
        // when it lies wholly in here; the inspector's rectangle is not that (U2, 10 Dec: a press there landed on the
        // search band).
        funkgui::Rect viewRect() const noexcept;
        // The rows' own area, under the pinned search and count (a pinned heading is drawn over its top while scrolled):
        // a press above it is the header's, never a row's.
        funkgui::Rect contentRect() const noexcept;
        funkgui::Rect filterRect() const noexcept;
        funkgui::Rect changedRect() const noexcept;
        // SECTIONS (the lead's ruling, item 8 (4c)): beside the filter, a menu of the page's headings; a pick shows the
        // whole page again and puts that heading at the top. Only on a page of two headings or more: empty otherwise.
        funkgui::Rect sectionsRect() const noexcept;
        std::vector<std::string> sections() const;   // the page's headings, in order
        bool goToSection(const std::string& heading);   // false: no such heading
        int focusedField() const noexcept;
        int focusedRow() const noexcept { return focus_; }   // a row of rows(): a field's, a heading's or a table's
        // FG4 (F1): the help asked for is the focused row's: what the pointer rests on is set aside until it moves.
        void helpOfFocus() noexcept
        {
            hoverRow_ = hoverPart_ = -1;
            hoverDot_ = hoverSections_ = false;
        }
        bool typing() const noexcept { return editing_ >= 0; }
        const std::string& typed() const noexcept { return edit_.text(); }
        int typedField() const noexcept { return editing_; }   // the field being typed, -1: none
        const std::string& refusal() const noexcept { return refusal_; }
        // The refusal's sentence as drawn: wrapped to the row's width, every word kept.
        std::vector<std::string> refusalShown() const;
        // The focused row's outline (its stroke's centre line, kFocusStroke wide) and a changed field's dot, on screen;
        // false when there is none to show.
        static constexpr float kFocusStroke = 2.0f;
        bool focusMarkRect(funkgui::Rect& mark) const;
        bool changedDotRect(int field, funkgui::Rect& dot) const;
        float scroll() const noexcept { return scroll_; }
        float contentHeight() const noexcept { return contentH_; }
        int shownFields() const noexcept;    // fields the rows hold now (filter and CHANGED applied)
        // A row of rows(), on screen (scrolled; empty when there is none).
        funkgui::Rect rowRect(int row) const;
        // An action row's k-th button, on screen (empty when there is none).
        funkgui::Rect actionRect(int row, int k) const;
        // The focus on the action `id` (back from the page's remake after it was pressed); false when there is none.
        bool focusAction(const std::string& id);
        // The id of the action the focus is on ("" none).
        std::string focusedAction() const;
        // Begins typing a field's value (as a click on it does): false when it is not shown.
        bool beginTyping(int field);
        // The focus on the first field or table (a page just shown); false when there is none.
        bool focusFirst();
        // The focus on the table row whose fields include `field` (back from the table's page); false when none.
        bool focusTable(int field);
        // The text a field's value shows (its number, or a choice's name, or ON / OFF) and its unit.
        std::string valueText(int field) const;
        // The stored figure in the user's unit (J2, 29 Nov, the owner's report 7.8): the shortest text, at most nine
        // significant digits, that reads back to the stored number (a number's: else as valueText). Typing begins
        // with it, all selected; at rest the row shows valueText (the field's decimals).
        std::string storedText(int field) const;
        std::string unitText(int field) const;

        // Item
        void setPlace(const funkgui::Rect& r, bool shown) override;
        void draw(funkgui::Canvas& c, const funkgui::Theme& th, bool focusRing) const override;
        funkgui::Cursor cursorAt(funkgui::Point p) const override;
        void pointerMove(const funkgui::PointerEvent& e) override;
        void pointerDown(const funkgui::PointerEvent& e, funkgui::GestureController& g, funkgui::HostServices& h) override;
        void pointerDrag(const funkgui::PointerEvent& e, funkgui::GestureController& g) override;
        void pointerUp(const funkgui::PointerEvent& e, funkgui::GestureController& g) override;
        void doubleClick(const funkgui::PointerEvent& e, funkgui::GestureController& g) override;
        bool wheel(const funkgui::WheelEvent& e, funkgui::GestureController& g, double now) override;
        bool key(const funkgui::KeyEvent& e, funkgui::GestureController& g) override;
        bool takesAllKeys() const override { return editing_ >= 0 || filtering_; }
        void focusChanged(bool focused) override;
        void accessibility(std::vector<funkgui::A11yItem>& out) const override;
        bool a11yAction(uint32_t id, funkgui::A11yAction a, double v, funkgui::GestureController& g) override;
        bool help(std::string& title, std::string& body, funkgui::Rect& anchor) const override;
        int helpPart() const override;
        // A controller's command (EditCommand.h), through what the keys and the wheel already do: rowUp/rowDown move
        // the focus (headings and tables too, the view following); value* nudge the focused field as the wheel does
        // (Coarse: ten nudges; fine: a tenth; a burst one undo step until it rests 0.5 s; a value the document refuses
        // says why under its row); activate flips a switch, folds a group, steps a choice, opens a table (a number:
        // false); toDefault; changedOnly (the focus kept on its field); back lets the focus go. Pages, workspaces,
        // undo and redo: false (the frame's).
        bool edit(EditCommand cmd, bool fine) override;
        uint64_t drawKey() const override;

    protected:
        void step(float dt) override;
        bool still() const override { return shownScroll_ == scroll_; }
        const char* kind() const override { return "inspector"; }

    private:
        void layout();
        // The heading pinned at the top of the rows while they are scrolled (pushed up by the next), and its row; -1: none.
        int pinnedHeading(funkgui::Rect& at) const noexcept;
        float headerH() const noexcept;
        int rowAt(funkgui::Point p) const;   // the row under p (in widget px, scrolled), -1: none
        int fieldAt(funkgui::Point p) const; // its field, -1: none
        void pointerAt(funkgui::Point p);    // the pointer is there; moved, the row there is the wheel's
        funkgui::Rect onScreen(const funkgui::Rect& r) const noexcept;
        bool matches(int field) const;
        bool wordsIn(const std::string& text) const;   // every word of the filter is in text, any case
        bool changed(int field) const;
        void rebuild();                      // the shown outline from the filter and CHANGED, then the layout
        void commit();
        bool nudge(int field, int dir, bool fine);   // false: nothing moved (at an end, or refused: said)
        void setValue(int field, double si);  // one undo step
        void toDefault(int field);
        void openMenu(int field, const funkgui::Rect& at, funkgui::HostServices& h);
        void keepInView(int row);
        void scrollTo(float s);
        void focusRow(int row);
        bool moveFocus(int dir);             // to the next field, table, action row or heading; false at the end
        int actionAt(int row, funkgui::Point p) const;   // the k-th action of an action row under p, -1: none
        const OutlineEntry* actionOf(int row, int k) const;
        void press(const OutlineEntry& action);
        std::string rangeText(int field) const;
        std::string numberText(int field, double si) const;

        void drawRows(funkgui::Canvas& c, const Look& l) const;
        void drawValueBox(funkgui::Canvas& c, const Look& l, const Row& r, const funkgui::Rect& box, bool hot) const;
        void drawHeading(funkgui::Canvas& c, const Look& l, const Row& r, const funkgui::Rect& at) const;
        void drawHeader(funkgui::Canvas& c, const Look& l) const;

        FieldDoc& doc_;
        const Units& units_;
        Style style_;
        Outline outline_, filtered_;
        std::vector<int> searchable_;
        std::function<void(int, double)> onMoved_;
        void move(int field, double to);     // sets it, then says so (setOnMoved)
        std::vector<std::string> folded_;
        std::vector<std::string> opened_;    // the headings opened that start folded (OutlineEntry::folded)
        std::vector<Row> rows_;
        std::string cardTitle_, cardMore_;
        bool card_ = false;
        std::function<void(const OutlineEntry&)> onTable_, onAction_;
        Outline absent_;                     // the workspace's other pages' absent fields (setAbsent)
        int hoverPart_ = -1, focusPart_ = 0; // the action under the pointer, and the one focused, of their rows
        bool hoverDot_ = false;              // the pointer on a changed dot (its press puts the default back)
        bool hoverSections_ = false;         // the pointer on SECTIONS
        funkgui::Rect dotHit(int row) const;
        int pressAction_ = -1, pressPart_ = -1;   // a press on an action: its row and its place in the row
        funkgui::text::LineEdit filter_;
        bool filtering_ = false, changedOnly_ = false;
        std::vector<std::pair<std::string, std::vector<int>>> headingsOf_;   // each heading of the outline, the fields under it
        float scroll_ = 0.0f, shownScroll_ = 0.0f, contentH_ = 0.0f;
        int focus_ = -1;                     // a row (a field's)
        int hoverRow_ = -1;
        funkgui::Point pointer_{ -1.0f, -1.0f };
        int under_ = -1;                     // the field it went to, the only one its wheel writes to; -1: none
        // typing a value
        int editing_ = -1;                   // the field typed, -1: none
        ValueEdit edit_;                     // left as it began, it writes nothing
        std::string refusal_;
        int refusedField_ = -1;
        // a press: scrub (sideways on a value) or a click
        int pressRow_ = -1;
        funkgui::Point pressAt_{};           // where the travel is measured from: the press, or where Shift last changed
        float press01_ = 0.0f;               // the value there, of its travel
        bool scrubFine_ = false;
        float start01_ = 0.0f;               // the value at the press; back at it, the scrub is taken back whole
        bool scrubMoved_ = false;            // the scrub has written something
        bool scrubbing_ = false;
        bool pressOpen_ = false;             // the press's gesture is open, from the press on a number to its release
        bool lost_ = false;                  // the pointer was taken away: the release to come has no place
        void closePress();
        void closeWheel();                   // a burst still open is a step now
        void keysLost() override;
        // the wheel's burst: one undo step until it rests
        int wheelField_ = -1;
        float wheelRest_ = 0.0f;
        WheelSteps wheel_;
        float swipeRest_ = 1.0f;             // s since the wheel or a swipe scrolled the rows: it goes on scrolling them until 0.5
        std::uint64_t docSeen_ = 0;
        // the refusal the rows were laid out for (a refused row grows to hold its sentence)
        int refusalLaidField_ = -1;
        std::string refusalLaid_;
        std::vector<std::string> refusalLines(float width) const;
        funkgui::Rect changedDot(const Row& r, const funkgui::Rect& at) const;
    };
}
