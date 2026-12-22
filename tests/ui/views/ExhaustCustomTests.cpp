// tests/ui/views/ExhaustCustomTests.cpp: EXHAUST over a custom engine (engine.custom): the exhaust of the engine the
// simulator runs (sim/engine.fm customLayout()), not of the layout dial's, whose table keeps only the pipes' sizes.
// The expected collectors are the simulator's own, read out of the running program (docs/handoffs/iex.md).
#include "ViewKit.h"

#include "views/exhaust/ExhaustDemo.h"
#include "views/exhaust/ExhaustModel.h"
#include "views/exhaust/ExhaustWorkspace.h"

#include <string>
#include <vector>

namespace
{
    using namespace tee::test::views;
    namespace ex = tee::ui::exhaust;

    // A custom engine as a build file gives it: the fields of content/builds that the layout reads.
    struct Custom
    {
        const char* name;
        int layout, cylinders, rotors;
        std::vector<double> bankAngle, bank, pin, fireRev;
    };

    std::vector<tee::ui::FieldInfo> customFields()
    {
        std::vector<tee::ui::FieldInfo> out = ex::exhaustDemoFields();
        const auto add = [&](const std::string& path, tee::ui::FieldKind kind, double lo, double hi) {
            tee::ui::FieldInfo f;
            f.path = path;
            f.label = path;
            f.kind = kind;
            f.min = lo;
            f.max = hi;
            f.def = lo > 0.0 || hi < 0.0 ? lo : 0.0;
            out.push_back(f);
        };
        add("engine.custom", tee::ui::FieldKind::toggle, 0, 1);
        add("engine.cylinders", tee::ui::FieldKind::integer, 1, 16);
        add("engine.rotors", tee::ui::FieldKind::integer, 0, 4);
        add("boost.model", tee::ui::FieldKind::integer, 0, 1);
        for (int i = 0; i < 16; ++i)
        {
            const std::string at = "[" + std::to_string(i) + "]";
            if (i < 4)
                add("engine.bankAngle" + at, tee::ui::FieldKind::number, -360, 360);
            add("engine.bank" + at, tee::ui::FieldKind::integer, 0, 3);
            add("engine.pin" + at, tee::ui::FieldKind::number, 0, 720);
            add("engine.fireRev" + at, tee::ui::FieldKind::integer, 0, 1);
        }
        return out;
    }

    void set(tee::ui::FieldDoc& doc, const std::string& path, double v) { doc.set(doc.find(path), v); }

    void load(tee::ui::FieldDoc& doc, const Custom& c)
    {
        set(doc, "engine.layout", c.layout);
        set(doc, "boost.kind", 0);
        set(doc, "engine.custom", 1);
        set(doc, "engine.cylinders", c.cylinders);
        set(doc, "engine.rotors", c.rotors);
        const auto each = [&](const char* path, const std::vector<double>& v) {
            for (std::size_t i = 0; i < v.size(); ++i)
                set(doc, std::string(path) + "[" + std::to_string(i) + "]", v[i]);
        };
        each("engine.bankAngle", c.bankAngle);
        each("engine.bank", c.bank);
        each("engine.pin", c.pin);
        each("engine.fireRev", c.fireRev);
    }

    // each port's collector, as "00001111"
    std::string collectors(const ex::ExhaustBuild& b)
    {
        std::string out;
        for (int i = 0; i < b.ports; ++i)
            out += static_cast<char>('0' + b.portTo[static_cast<std::size_t>(i)]);
        return out;
    }

    // content/builds/engines/v16-45, rotary-3, bike-triple and archetypes/vr6-28
    const Custom kV16{ "v16-45", 12, 16, 0, { -22.5, 22.5 }, { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 },
                       { 337.5, 157.5, 247.5, 67.5, 67.5, 247.5, 157.5, 337.5, 337.5, 157.5, 247.5, 67.5, 67.5, 247.5, 157.5, 337.5 },
                       { 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1 } };
    const Custom kRotary3{ "rotary-3", 12, 3, 3, { 0 }, { 0, 0, 0 }, { 0, 240, 120 }, { 0, 0, 0 } };
    const Custom kTriple{ "bike-triple", 7, 3, 0, { 0 }, { 0, 0, 0 }, { 0, 120, 240 }, { 0, 0, 1 } };
    const Custom kVr6{ "vr6-28", 10, 6, 0, { 7.5, -7.5 }, { 0, 1, 0, 1, 0, 1 }, { 7.5, 232.5, 127.5, 112.5, 247.5, 352.5 }, { 0, 1, 0, 1, 0, 1 } };
    // a straight six firing 1-2-4-6-5-3 (every other one to each header would be 1-4-5 and 2-6-3, so the table's halves show
    // that its split is kept) and a flat-plane four of one's own
    const Custom kSix{ "six", 10, 6, 0, { 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 240, 120, 120, 240, 0 }, { 0, 0, 1, 0, 1, 1 } };
    const Custom kFour{ "four", 5, 4, 0, { 0 }, { 0, 0, 0, 0 }, { 0, 180, 180, 0 }, { 0, 1, 0, 1 } };

    // engines/bike-i4-600 (listed as a Crossplane I4, firing evenly), bike-twin-180 (listed as a Twin 270), bike-cruiser's
    // 45-degree V-twin, and a V8 on the crossplane's list with a flat-plane crank and with its own
    const Custom kI4600{ "bike-i4-600", 7, 4, 0, { 0 }, { 0, 0, 0, 0 }, { 0, 180, 180, 0 }, { 0, 0, 1, 1 } };
    const Custom kTwin180{ "bike-twin-180", 2, 2, 0, { 0 }, { 0, 0 }, { 0, 180 }, { 0, 0 } };
    const Custom kVtwin{ "v-twin 45", 3, 2, 0, { -22.5, 22.5 }, { 0, 1 }, { 0, 0 }, { 0, 0 } };
    const Custom kFlat8{ "flat-plane V8", 12, 8, 0, { -45, 45 }, { 0, 0, 0, 0, 1, 1, 1, 1 }, { 0, 180, 180, 0, 0, 180, 180, 0 }, { 0, 0, 1, 1, 0, 0, 1, 1 } };
    const Custom kCross8{ "crossplane V8", 12, 8, 0, { -45, 45 }, { 0, 1, 0, 1, 0, 1, 0, 1 }, { 0, 0, 270, 270, 90, 90, 180, 180 }, { 0, 1, 1, 0, 1, 1, 0, 0 } };

    // Its title names the engine that fires, not the one the dial lists.
    VIEW_TEST(testExhaustTitle, "exhaust.custom.title")
    {
        const struct
        {
            const Custom& engine;
            const char* name;
        } cases[] = { { kI4600, "Inline 4" }, { kTwin180, "2 cylinders" }, { kVtwin, "V-twin 45" }, { kFlat8, "8 cylinders" },
                      { kCross8, "V8 crossplane" }, { kTriple, "Inline 3" }, { kSix, "Inline 6" }, { kVr6, "6 cylinders" }, { kV16, "16 cylinders" } };
        for (const auto& c : cases)
        {
            tee::ui::MemoryDoc doc{ customFields() };
            load(doc, c.engine);
            const std::string says = ex::resolveExhaust(doc).sentence();
            CHECK_MSG(says.rfind(std::string(c.name) + ", ", 0) == 0, std::string(c.engine.name) + ": " + says);
        }
        return 0;
    }

    VIEW_TEST(testExhaustCustom, "exhaust.custom")
    {
        const struct
        {
            const Custom& engine;
            const char* to;
            int sides;
            const char* says;
        } cases[] = {
            { kV16, "0000000011111111", 2, "16 cylinders, 16 into 2" },
            { kRotary3, "000", 1, "3 rotors, 3 into 1" },
            { kTriple, "000", 1, "Inline 3, 3 into 1" },
            { kVr6, "010101", 1, "6 cylinders, 6 into 2" },
            { kSix, "000111", 1, "Inline 6, 6 into 2" },      // the table's own split, kept
            { kFour, "0000", 1, "Inline 4, 4 into 1" },
        };
        for (const auto& c : cases)
        {
            tee::ui::MemoryDoc doc{ customFields() };
            load(doc, c.engine);
            const ex::ExhaustBuild b = ex::resolveExhaust(doc);
            CHECK_MSG(collectors(b) == c.to, std::string(c.engine.name) + " joins " + collectors(b));
            CHECK_MSG(b.sides == c.sides, std::string(c.engine.name) + " has sides " + std::to_string(b.sides));
            CHECK_MSG(b.sentence().rfind(c.says, 0) == 0, std::string(c.engine.name) + ": " + b.sentence());
        }
        {
            // twin turbos a bank each on a one-bank four: two headers that each fire evenly, with the machine's boost alone
            tee::ui::MemoryDoc doc{ customFields() };
            load(doc, kFour);
            set(doc, "boost.kind", 2);
            CHECK_MSG(collectors(ex::resolveExhaust(doc)) == "0000", collectors(ex::resolveExhaust(doc)));
            set(doc, "boost.model", 1);
            CHECK_MSG(collectors(ex::resolveExhaust(doc)) == "0110", collectors(ex::resolveExhaust(doc)));
        }
        {
            // one the simulator refuses (every pin 0: they fire together) runs the dial's engine; so does custom off
            tee::ui::MemoryDoc doc{ customFields() };
            load(doc, kV16);
            for (int i = 0; i < 16; ++i)
                set(doc, "engine.pin[" + std::to_string(i) + "]", 0);
            CHECK_MSG(collectors(ex::resolveExhaust(doc)) == "01010101", collectors(ex::resolveExhaust(doc)));
            load(doc, kV16);
            set(doc, "engine.custom", 0);
            CHECK(collectors(ex::resolveExhaust(doc)) == "01010101" && ex::resolveExhaust(doc).name.empty());
        }
        return 0;
    }

    // Behind a machine's turbines the crossover is drawn after the main pipes, where the simulator puts it whatever
    // exhaust.crossAt says (slots.fm build()): content/builds/boost/twin-turbo-v8. The same V8 unboosted keeps it at the head,
    // as does one under the older boost model, whose turbo is no housing.
    VIEW_TEST(testExhaustCrossoverTurbo, "exhaust.crossover.turbo")
    {
        const struct
        {
            const char* name;
            double kind, model, field;
            bool after;
        } cases[] = {
            { "twin-turbo-v8", 2, 1, 0, true },  { "unboosted", 0, 0, 0, false }, { "unboosted, the machine's model", 0, 1, 0, false },
            { "the older boost model", 2, 0, 0, false }, { "unboosted, after the main pipes", 0, 0, 1, true },
        };
        for (const auto& c : cases)
        {
            tee::ui::DemoRig demo(4.6);
            tee::ui::MemoryDoc doc{ customFields() };
            set(doc, "engine.layout", 12);
            set(doc, "boost.kind", c.kind);
            set(doc, "boost.model", c.model);
            set(doc, "exhaust.crossAt", c.field);
            tee::ui::WorkspaceContext ctx{ doc, demo.engine, demo.engine, demo.engine, demo.units, demo.selection, demo.app };
            const std::unique_ptr<tee::ui::Workspace> ws = tee::ui::makeExhaustWorkspace(ctx);
            funkgui::HeadlessHost host(*ws, 0, 1.0f);
            host.resize(1128, 874);
            ws->place({ 0.0f, 0.0f, 1128.0f, 874.0f });
            host.tick(3);
            // pressed on the stage between the lanes, and along the left lane: which comes first, it or the main pipe's end
            float cross = -1.0f, mainEnd = -1.0f;
            for (float x = 240.0f; x < 1100.0f; x += 4.0f)
            {
                host.click(x, 84.0f + 716.0f * 0.40f);
                if (cross < 0.0f && demo.selection.path() == "exhaust.crossover")
                    cross = x;
                host.click(x, 84.0f + 716.0f * 0.25f);
                if (demo.selection.path() == "exhaust.main[0]")
                    mainEnd = x;
            }
            CHECK_MSG(cross > 0.0f && mainEnd > 0.0f, std::string(c.name) + ": no crossover or main pipe to press");
            CHECK_MSG((cross > mainEnd) == c.after, std::string(c.name) + ": crossover at " + std::to_string(cross) + ", main pipe to " + std::to_string(mainEnd));
        }
        return 0;
    }

    // On the stage: the V16's sixteenth primary is there to press, at the frame's smallest stage too.
    VIEW_TEST(testExhaustCustomStage, "exhaust.custom.stage")
    {
        for (const auto& size : { std::pair<int, int>{ 696, 574 }, std::pair<int, int>{ 1128, 874 } })
        {
            tee::ui::DemoRig demo(4.6);
            tee::ui::MemoryDoc doc{ customFields() };
            load(doc, kV16);
            tee::ui::WorkspaceContext ctx{ doc, demo.engine, demo.engine, demo.engine, demo.units, demo.selection, demo.app };
            const std::unique_ptr<tee::ui::Workspace> ws = tee::ui::makeExhaustWorkspace(ctx);
            funkgui::HeadlessHost host(*ws, 0, 1.0f);
            host.resize(size.first, size.second);
            ws->place({ 0.0f, 0.0f, static_cast<float>(size.first), static_cast<float>(size.second) });
            host.tick(3);
            std::vector<bool> reached(16, false);
            for (float y = 84.0f; y < static_cast<float>(size.second) - 74.0f; y += 2.0f)
            {
                host.click(90.0f, y);
                for (std::size_t i = 0; i < 16; ++i)
                    if (demo.selection.path() == "exhaust.primary[" + std::to_string(i) + "]")
                        reached[i] = true;
            }
            for (std::size_t i = 0; i < 16; ++i)
                CHECK_MSG(reached[i], "primary " + std::to_string(i + 1) + " at " + std::to_string(size.first));
            picture("exhaust.custom.v16." + std::to_string(size.first), host);
        }
        return 0;
    }
}
