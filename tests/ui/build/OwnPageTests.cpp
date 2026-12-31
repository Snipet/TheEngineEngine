// tests/ui/build/OwnPageTests.cpp: build.outline.holds: what the workspaces' own pages hold, said here by path. The other
// cases of build.outline.* hold a page's outline and its text to each other; both are made from one description, so what it
// loses they lose together (VER-E's find, on insp1-engine).
//
// Since then every page that a workspace has of its own is said whole: EnginePagesTests.cpp, SectionPagesTests.cpp (VALVES,
// LISTEN), PartPagesTests.cpp (EXHAUST, CAR, AIR, TUNE).
// NOT SAID BY PATH, so look here first for the next gap: ENGINE's amber lines (a layout refused, a size out of the usual:
// engine.refused and engine.warnings read them in the text), the words of a result or of an absent field's reason, and the
// frame's generated pages (build.outline.generated).
#include "build/BuildKit.h"

#include "kit/inspect/Outline.h"

#include <algorithm>
#include <string>
#include <vector>

namespace
{
    using tee::ui::OutlineEntry;

    // A page as a line each: a heading, a field's path, a table's array or path in brackets; what else it says is left out.
    std::vector<std::string> pageOf(tee::test::build::Rig& rig, const char* workspace, const char* selected)
    {
        tee::ui::AppFrame& f = *rig.frame;
        f.selection().select(selected);
        const tee::ui::Outline page = f.workspace(f.find(workspace)).inspectorOutline();
        f.selection().select({});
        std::vector<std::string> out;
        for (const OutlineEntry& e : page)
            if (e.kind == OutlineEntry::Kind::heading)
                out.push_back(e.text);
            else if (e.kind == OutlineEntry::Kind::field)
                out.push_back(rig.doc->info(e.field).path);
            else if (e.kind == OutlineEntry::Kind::table)
            {
                const tee::ui::FieldInfo& first = rig.doc->info(e.fields.front());
                out.push_back("[" + (first.array.empty() ? first.path : first.array) + "]");
            }
        return out;
    }

    std::string words(const std::vector<std::string>& lines)
    {
        std::string out;
        for (const std::string& l : lines)
            out += (out.empty() ? "" : ", ") + l;
        return out;
    }

    // Fails under: shownOf() keeping one array of a section; ENGINE's cylinder page without which cylinder; AIR's pages without their title;
    // VALVES' springs without the lab's note; a field, a table or
    // a section of these pages lost, moved, or another's.
    BUILD_TEST(outlineHoldsTest, "build.outline.holds")
    {
        const auto set = [&](const char* path, double v) {
            const int i = rig.doc->find(path);
            CHECK_MSG(i >= 0, path);
            if (i >= 0)
                rig.doc->set(i, v);
        };
        const auto holds = [&](const char* workspace, const char* selected, const std::vector<std::string>& want) {
            const std::vector<std::string> have = pageOf(rig, workspace, selected);
            CHECK_MSG(have == want, std::string(workspace) + " / " + selected + ": holds " + words(have) + "; wanted " + words(want));
        };
        set("engine.custom", 1.0);
        set("engine.cycle", 0.0);
        set("engine.rotors", 0.0);
        set("engine.cylinders", 6.0);
        // One's own engine: its cylinders with their four arrays, in order.
        const std::vector<std::string> whole = pageOf(rig, "engine", "");
        const auto at = std::find(whole.begin(), whole.end(), "CYLINDERS");
        const auto next = std::find(whole.begin(), whole.end(), "SIZE");
        CHECK_MSG(at < next && next != whole.end(), words(whole));
        if (at < next)
        {
            const std::vector<std::string> cylinders(at, next);
            const std::vector<std::string> tail = { "[engine.bank]", "[engine.pin]", "[engine.fireRev]", "[engine.place]" };
            CHECK_MSG(cylinders.size() > tail.size() && std::equal(tail.rbegin(), tail.rend(), cylinders.rbegin()), words(cylinders));
            CHECK_MSG(std::count(cylinders.begin(), cylinders.end(), "engine.cylinders") == 1, words(cylinders));
        }
        // Each cylinder its own four.
        for (const int k : { 0, 3, 5 })
        {
            const std::string n = "[" + std::to_string(k) + "]";
            holds("engine", ("engine.cylinder" + n).c_str(),
                  { "CYLINDER " + std::to_string(k + 1), "engine.bank" + n, "engine.pin" + n, "engine.fireRev" + n, "engine.place" + n });
        }
        // A page of each other workspace that has pages of its own (a heading is the fields' group in the Spec; the page's title
        // where they have none).
        set("valve.model", 1.0);
        holds("valves", "valve.head", { "HEAD", "valve.valves", "valve.dIn", "valve.dEx", "valve.portIn", "valve.portEx" });
        holds("exhaust", "exhaust.muffler[1]", { "CHAIN", "exhaust.mufKind[1]", "exhaust.mufSize[1]", "exhaust.mufLen[1]", "exhaust.bypass[1]", "MUFFLER (RIGHT)", "exhaust.muffler" });
        set("car.model", 1.0);
        holds("car", "car.aero", { "BODY", "car.cdA", "car.clA", "car.aeroBalance" });
        holds("air", "boost.nitrous", { "EXTRAS", "boost.nitrousShot", "boost.nitrousBottle" });
        holds("air", "env.outside", { "OUTSIDE AIR", "env.pressure", "env.temperature" });   // (no group: the page's own title)
        // The note at the top of VALVES' pages while the lab is off, on the page VER-E lost it from.
        set("valve.model", 0.0);
        rig.frame->selection().select("valve.springs");
        const tee::ui::Outline springs = rig.frame->workspace(rig.frame->find("valves")).inspectorOutline();
        rig.frame->selection().select({});
        std::string note;
        for (std::size_t i = 0; i < springs.size() && springs[i].kind == OutlineEntry::Kind::note; ++i)
            note += (note.empty() ? "" : " ") + springs[i].text;
        CHECK_MSG(note == "THE LAB IS OFF: THESE TAKE EFFECT WITH THE LAB MODEL", "valves / valve.springs says '" + note + "'");
        set("sound.model", 1.0);
        holds("listen", "", { "HEARD FROM", "sound.model", "sound.camera", "sound.distance", "PLACE", "sound.place", "sound.ground",
                              "sound.enginePlace", "THE FREE LISTENER", "sound.listenerX", "sound.listenerY", "sound.listenerZ",
                              "sound.facing", "ROOM", "sound.room", "sound.windows", "LEVELS", "sound.level", "sound.intake",
                              "sound.mechanical", "REFERENCE MODE ONLY", "sound.view", "MORE", "sound.autoLevel" });
        return 0;
    }
}
