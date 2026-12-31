// ui/kit/inspect/Outline.h: what an inspector page holds, in order, whatever draws it (card J2's inspector designs,
// docs/ui-kit.md "Inspector designs"): its headings, its fields, its tables and its notes. Read from a page of .gui text
// (outlineOf a FieldPage), or built from the fields (INSP-1: outline::ofFields and what stands beside it, below), so a
// workspace's own arrangement (its sections, their order, its warnings) is kept by every design without the workspace
// knowing about them.
#pragma once

#include "kit/bind/Binding.h"
#include "kit/bind/Fields.h"

#include <string>
#include <vector>

namespace tee::ui
{
    struct OutlineEntry
    {
        // J2 (29 Nov, U2's ENGINE sidebar): a result (a read-only value), an action (a button the workspace answers), a
        // field absent in this state (no row; the search answers it with its reason). PanelSpec.h's GuiRole.
        enum class Kind : std::uint8_t { heading, field, table, note, result, action, absent };
        Kind kind = Kind::field;
        std::string text;            // a heading's or a note's text; a table's title; a result's or an action's label;
                                     // an absent field's reason
        int field = -1;              // a field's index in the document (an absent field's too, -1 when the document has
                                     // no such path)
        std::vector<int> fields;     // a table's fields (a map or a curve: one; an array: its elements)
        std::string widget;          // a table's element: "map", "curve", "array"
        std::string value;           // a result's value; an action's id; an absent field's path
        std::string help;            // an action's hover help
        bool lit = false;            // an action in force
        bool folded = false;         // a heading that starts folded, until a person opens it. The list's alone: a page's .gui
                                     // text has no word for it, and reads back open
    };
    using Outline = std::vector<OutlineEntry>;

    // The page's outline: a section's title is a heading, a control is its field, a map, a curve or an array is a
    // table, a label is a note (or a result, an action: its role); a field the page shows twice comes once. Absent
    // fields come last, whatever their place in the page, and a field the page shows is never absent.
    Outline outlineOf(const FieldPage& page, const FieldDoc& doc);
    // Fields in the document's order as an outline: a heading at each change of section or ui::group, tables in place.
    Outline outlineOf(const FieldDoc& doc, const std::vector<int>& fields);
    // Every field an outline holds (a table's too), in order; an absent field is not held.
    std::vector<int> fieldsOf(const Outline& outline);

    // ---- a page built directly (INSP-1) ----------------------------------------------------------------------------
    // The page's entries as a page of .gui text reads back: the same texts at the same lengths (a double quote or a new
    // line reads as '), so a page built here is, entry for entry, the one the text gave (build.outline.*). A page is an
    // Outline these are put into, in order, then page() of it.
    namespace outline
    {
        OutlineEntry heading(const std::string& title, bool folded = false);   // 24 characters at most; "" is no heading (page())
        OutlineEntry note(const std::string& line);              // one line, 48 characters at most
        OutlineEntry field(int f);
        OutlineEntry table(const FieldDoc& doc, int f);          // a map or a curve, titled by its label, else its path
        OutlineEntry array(const FieldDoc& doc, const std::string& path);   // an array's elements as one table; none there: no table
        OutlineEntry result(const std::string& label, const std::string& value);   // 48 characters each; a label may be ""
        OutlineEntry action(const std::string& id, const std::string& label, bool lit, const std::string& help);   // 48; 480
        OutlineEntry absent(const FieldDoc& doc, const std::string& path, const std::string& reason);   // a reason: 160
        // Words in lines of at most 46 characters, broken at spaces.
        std::vector<std::string> lines(const std::string& text);

        // The fields as a generated page has them (pageGui's page): a heading at each run of one ui::group (a run of none
        // has `title`, else its first field's section), its numbers, menus and switches, then its tables; an array of
        // many elements once, a table, at its first. No field: a note that there is nothing to set.
        Outline ofFields(const FieldDoc& doc, const std::vector<int>& fields, std::string_view title = {});

        // A page as a .gui text, which reads back as the same entries: a table's page (pageGui's text), and what the tests
        // read (docs/handoffs/insp1.md, step 8 takes the tests off it).
        std::string text(const FieldDoc& doc, const Outline& page);

        // The page of these entries, one of no words left out: a field once (one a table has shown is not shown again after it), a heading with
        // nothing under it left out, the absent fields last, each once and none the page shows.
        Outline page(Outline entries);
    }
}
