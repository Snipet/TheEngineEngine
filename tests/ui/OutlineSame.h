// tests/ui/OutlineSame.h: two outlines entry for entry, and a page of .gui text read back as the frame read it before a
// page was built directly (INSP-1). Shared by tests/ui/build/OutlineTests.cpp (the real Spec, the shipped builds) and
// tests/ui/views/OutlineTests.cpp (the demo's document).
#pragma once

#include "app/Workspace.h"
#include "kit/bind/Binding.h"
#include "kit/gui/Controls.h"
#include "kit/inspect/Outline.h"

#include <algorithm>
#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace tee::test
{
    // Every member of an entry, in words.
    inline std::string said(const tee::ui::OutlineEntry& e)
    {
        static const char* const kinds[] = { "heading", "field", "table", "note", "result", "action", "absent" };
        std::string s = std::string(kinds[static_cast<int>(e.kind)]) + " '" + e.text + "' field " + std::to_string(e.field) + " of";
        for (const int f : e.fields)
            s += " " + std::to_string(f);
        return s + " widget '" + e.widget + "' value '" + e.value + "' help '" + e.help + "'" + (e.lit ? " lit" : "");
    }

    // Where the two part, or "".
    inline std::string parts(const tee::ui::Outline& direct, const tee::ui::Outline& read)
    {
        for (std::size_t i = 0; i < std::max(direct.size(), read.size()); ++i)
        {
            const std::string a = i < direct.size() ? said(direct[i]) : "nothing", b = i < read.size() ? said(read[i]) : "nothing";
            if (a != b)
                return "entry " + std::to_string(i) + ": built " + a + "; read " + b;
        }
        return {};
    }

    // The outline a page of text gives when it is read back: a FieldPage made from it, outlineOf that.
    inline tee::ui::Outline readBack(tee::ui::FieldDoc& doc, const std::string& gui)
    {
        struct None final : tee::TelemetrySource
        {
            int findValue(std::string_view) const override { return -1; }
            double value(int) const override { return 0.0; }
            float outputPeak() const override { return 0.0f; }
        };
        None none;
        const tee::ui::Units units;
        tee::ui::GuiPanel::Options o;
        o.width = 340;
        o.height = 600;
        const tee::ui::FieldPage page(doc, units, none, tee::ui::Sources{ { "page.gui", gui } }, o);
        return outlineOf(page, doc);
    }

    // The page as its text reads back: a page of text has room for 64 fields (kMaxControls), the first in the document's order.
    // ENGINE's page of a two-stroke has 69 (build.outline.room).
    inline tee::ui::Outline withRoomFor64(tee::ui::Outline page)
    {
        std::vector<int> named;
        for (const tee::ui::OutlineEntry& e : page)
            if (e.kind == tee::ui::OutlineEntry::Kind::field)
                named.push_back(e.field);
        std::sort(named.begin(), named.end());
        const std::size_t room = static_cast<std::size_t>(tee::ui::kMaxControls);
        if (named.size() > room)
            std::erase_if(page, [last = named[room - 1]](const tee::ui::OutlineEntry& e) {
                return e.kind == tee::ui::OutlineEntry::Kind::field && e.field > last;
            });
        return page;
    }

    // A workspace's own page as it is now, against its text read back (each text once: what it holds is the text's and the
    // document's fields', never their values).
    class OwnPages
    {
    public:
        explicit OwnPages(tee::ui::FieldDoc& doc) : doc_(doc) {}

        // "" when the two are the same, or when it has no page of its own just now.
        std::string compare(const tee::ui::Workspace& ws)
        {
            const std::string gui = ws.inspectorPage();
            const tee::ui::Outline direct = ws.inspectorOutline();
            ++asked;
            if (gui.empty() || direct.empty())
                return gui.empty() == direct.empty() ? std::string() : gui.empty() ? "an outline and no text" : "a text and no outline";
            const auto [at, fresh] = read_.try_emplace(gui);
            if (fresh)
                at->second = readBack(doc_, gui);
            ++compared;
            return parts(withRoomFor64(direct), at->second);
        }
        std::size_t different() const { return read_.size(); }
        int asked = 0, compared = 0;

    private:
        tee::ui::FieldDoc& doc_;
        std::map<std::string, tee::ui::Outline> read_;
    };

    // What a person can select on a workspace's stage that has a page of its own ("" : nothing selected). `few`: one of the
    // engine's cylinders for all, and nothing of AIR and EXHAUST, whose pages no value changes.
    inline std::vector<std::string> ownSelections(std::string_view workspace, bool few = false)
    {
        if (few && (workspace == "air" || workspace == "exhaust"))
            return {};
        std::vector<std::string> out{ "" };
        const auto add = [&out](std::initializer_list<const char*> paths) { out.insert(out.end(), paths.begin(), paths.end()); };
        const auto each = [&out](const char* base, int n) {
            for (int i = 0; i < n; ++i)
                out.push_back(std::string(base) + "[" + std::to_string(i) + "]");
        };
        if (workspace == "air")
            add({ "env.outside", "intake.airbox", "boost.turbo", "boost.compressor", "boost.supercharger", "boost.intercooler",
                  "intake.throttle", "intake.plenum", "intake.runners", "boost.shaft", "boost.gate", "boost.blowOff", "boost.antiLag",
                  "boost.nitrous" });
        else if (workspace == "car")
            add({ "car.body", "car.tyres", "car.diffs", "car.gearbox", "car.aero", "car.brakes" });
        else if (workspace == "exhaust")
        {
            for (const char* base : { "exhaust.primary", "exhaust.collector" })
                each(base, 16);
            for (const char* base : { "exhaust.converter", "exhaust.main", "exhaust.resonator", "exhaust.muffler", "exhaust.bypass", "exhaust.tail" })
                each(base, 2);
            add({ "exhaust.crossover", "boost", "engine.tsHeader", "engine.tsDiffuser", "engine.tsBelly", "engine.tsBaffle",
                  "engine.tsStinger", "engine.tsSilencer" });
        }
        else if (workspace == "engine")
        {
            add({ "engine.layout", "engine.bore" });
            each("engine.cylinder", few ? 1 : 16);
        }
        else if (workspace == "valves")
            add({ "valve.intake", "valve.exhaust", "valve.timing", "valve.head", "valve.phasers", "valve.springs", "valve.ports",
                  "valve.powervalve", "valve.crankcase", "valve.scavenging" });
        return out;
    }
}
