// ui/kit/inspect/ValueEdit.h: a field's value typed (package IE-2, taken out of FieldInspector so that the inspector's
// rows and the handles on a drawing (kit/handles/) type a value by one rule):
//
//   valueNumber, valueUnit, valueRange   the figure as shown ("86.0"), its unit ("mm"), its range ("0.0 to 250.0 mm")
//   storedNumber                         the shortest text of at most nine figures that reads back to the stored number:
//                                        what typing begins with, so that Enter on it untouched writes nothing
//   readValue                            typed text to SI: in the shown unit or one it names ("86", "86 mm", "3.386 in"), a
//                                        choice by its name or number; refused in words when it is no value of the
//                                        field's, out of its range, or one `accepts` does not take; never clamped
//   ValueEdit                            the line being typed: begun with the stored figure all selected, its keys, read
//
// Nothing here writes: its owner does, inside its own gesture. UI thread only.
#pragma once

#include "kit/bind/Fields.h"
#include "kit/bind/Units.h"

#include <funkgui/text/LineEdit.h>

#include <functional>
#include <string>
#include <string_view>

namespace tee::ui
{
    std::string valueNumber(const FieldInfo& f, double si, const Units& units);
    std::string valueUnit(const FieldInfo& f, const Units& units);
    std::string valueRange(const FieldInfo& f, const Units& units);
    std::string storedNumber(const FieldInfo& f, double si, const Units& units);

    // The document's own rule beyond the range (FieldDoc::accepts); empty: every value in range is taken.
    using ValueRule = std::function<bool(double si, std::string* why)>;
    // False, `si` untouched, with a sentence in `refusal`.
    bool readValue(const FieldInfo& f, std::string_view text, const Units& units, const ValueRule& rule, double& si,
                   std::string& refusal);

    class ValueEdit
    {
    public:
        static constexpr int kMaxChars = 24;

        void begin(std::string stored);                  // all of it selected
        void end() noexcept { open_ = false; }
        bool open() const noexcept { return open_; }
        // Left as it began: its owner writes nothing.
        bool untouched() const noexcept { return line_.buffer == from_; }
        const std::string& text() const noexcept { return line_.buffer; }
        const funkgui::text::LineEdit& line() const noexcept { return line_; }
        void selectAll() noexcept;
        // A key that edits the line, Cmd or Ctrl + A among them. Enter, Escape and Tab are its owner's: false.
        bool key(const funkgui::KeyEvent& e);

    private:
        funkgui::text::LineEdit line_;
        std::string from_;
        bool open_ = false;
    };
}
