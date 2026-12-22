// tests/ui/views/ExhaustCustomTests.cpp: EXHAUST over a custom engine (engine.custom): the exhaust of the engine the
// simulator runs (sim/engine.fm customLayout()), not of the layout dial's, whose table keeps only the pipes' sizes.
// The expected collectors are the simulator's own, read out of the running program (docs/handoffs/iex.md).
#include "ViewKit.h"

#include "views/exhaust/ExhaustDemo.h"
#include "views/exhaust/ExhaustModel.h"
#include "views/exhaust/ExhaustWorkspace.h"

#include <cmath>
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
    // 45-degree V-twin
    const Custom kI4600{ "bike-i4-600", 7, 4, 0, { 0 }, { 0, 0, 0, 0 }, { 0, 180, 180, 0 }, { 0, 0, 1, 1 } };
    const Custom kTwin180{ "bike-twin-180", 2, 2, 0, { 0 }, { 0, 0 }, { 0, 180 }, { 0, 0 } };
    const Custom kVtwin{ "v-twin 45", 3, 2, 0, { -22.5, 22.5 }, { 0, 1 }, { 0, 0 }, { 0, 0 } };

    // An engine by where its cylinders fire (degrees after the first's) and stand: its pins and revolutions from them.
    Custom firing(const char* name, int layout, const std::vector<double>& bankAngle, const std::vector<double>& bank, const std::vector<double>& fire)
    {
        Custom c{ name, layout, static_cast<int>(fire.size()), 0, bankAngle, bank, {}, {} };
        const double first = bankAngle[static_cast<std::size_t>(bank[0])];
        for (std::size_t i = 0; i < fire.size(); ++i)
        {
            // fire = ((bank's angle - pin) mod 360) + 360 fireRev, less the first's (sim/core/layout.fm derive())
            const double angle = std::fmod(first + fire[i] + 720.0, 720.0);
            c.fireRev.push_back(angle >= 360.0 ? 1 : 0);
            c.pin.push_back(std::fmod(bankAngle[static_cast<std::size_t>(bank[i])] - angle + 1080.0, 360.0));
        }
        return c;
    }

    // Its title names the engine that fires, not the one the dial lists.
    VIEW_TEST(testExhaustTitle, "exhaust.custom.title")
    {
        struct Case
        {
            const Custom& engine;
            const char* name;
        };
        const std::vector<double> left{ 0, 0, 0, 0, 1, 1, 1, 1 }, across{ 0, 1, 0, 1, 0, 1, 0, 1 };
        // a crossplane V8 as sim/core/layouts.fm has it, and with its fourth firing called the first
        const Custom cross = firing("crossplane V8", 13, { -45, 45 }, across, { 0, 90, 450, 540, 270, 360, 180, 630 });
        const Custom crossOn = firing("crossplane V8 on its list", 12, { -45, 45 }, across, { 0, 90, 450, 540, 270, 360, 180, 630 });
        const Custom crossLate = firing("crossplane V8 from another cylinder", 12, { -45, 45 }, { 0, 1, 0, 1, 1, 0, 1, 0 }, { 0, 90, 180, 270, 360, 450, 540, 630 });
        const Custom flat = firing("flat-plane V8", 12, { -45, 45 }, left, { 0, 180, 540, 360, 630, 90, 450, 270 });
        const Custom flatOn = firing("flat-plane V8 on its list", 13, { -45, 45 }, left, { 0, 180, 540, 360, 630, 90, 450, 270 });
        const Custom vtwinOther = firing("V-twin 45 led by its other bank", 3, { -22.5, 22.5 }, { 0, 1 }, { 0, 315 });
        const Custom vtwin60 = firing("V-twin 60", 3, { -30, 30 }, { 0, 1 }, { 0, 420 });
        const Custom crossFour = firing("crossplane four on the inline's list", 5, { 0 }, { 0, 0, 0, 0 }, { 0, 180, 450, 270 });
        const Custom nearly = firing("a four some 20 degrees off even", 5, { 0 }, { 0, 0, 0, 0 }, { 0, 200, 340, 540 });
        const Custom v6 = firing("V6 on the six's list", 10, { -30, 30 }, { 0, 1, 0, 1, 0, 1 }, { 0, 120, 240, 360, 480, 600 });
        const Custom twoRotors{ "two rotors", 12, 2, 2, { 0 }, { 0, 0 }, { 0, 180 }, { 0, 0 } };
        const Custom oneRotor{ "one rotor", 12, 1, 1, { 0 }, { 0 }, { 0 }, { 0 } };
        const Case cases[] = {
            { kI4600, "Inline 4" },       { kTwin180, "2 cylinders" },   { kVtwin, "V-twin 45" },         { vtwinOther, "V-twin 45" },
            { vtwin60, "2 cylinders" },   { crossOn, "V8 crossplane" },  { crossLate, "V8 crossplane" },  { cross, "8 cylinders" },
            { flat, "8 cylinders" },      { flatOn, "V8 flat-plane" },   { crossFour, "Crossplane I4" },  { nearly, "4 cylinders" },
            { v6, "6 cylinders" },        { twoRotors, "Rotary" },       { kRotary3, "3 rotors" },        { oneRotor, "1 rotor" },
            { kTriple, "Inline 3" },      { kSix, "Inline 6" },          { kVr6, "6 cylinders" },         { kV16, "16 cylinders" },
        };
        for (const auto& c : cases)
        {
            tee::ui::MemoryDoc doc{ customFields() };
            load(doc, c.engine);
            const std::string says = ex::resolveExhaust(doc).sentence();
            CHECK_MSG(says.rfind(std::string(c.name) + ", ", 0) == 0, std::string(c.engine.name) + ": " + says);
            // (one the simulator refuses would have the dial's name for free: none of these is)
            CHECK_MSG(!ex::resolveExhaust(doc).name.empty(), std::string(c.engine.name) + " is refused");
        }
        return 0;
    }

    // bike-cruiser (a V-twin on the dial's one-pipe layout) and engines/w12 (four banks: 2 and 3 breathe as 0 and 1); a four
    // that fires unevenly and an inline five that fires evenly, neither to be split between twin turbos
    const Custom kCruiser{ "bike-cruiser", 3, 2, 0, { 22.5, -22.5 }, { 0, 1 }, { 22.5, 22.5 }, { 0, 0 } };
    const Custom kW12{ "w12", 12, 12, 0, { -43.5, -28.5, 28.5, 43.5 }, { 0, 1, 0, 1, 0, 1, 2, 3, 2, 3, 2, 3 },
                       { 316.5, 211.5, 76.5, 91.5, 196.5, 331.5, 328.5, 223.5, 88.5, 103.5, 208.5, 343.5 }, { 0, 1, 0, 1, 0, 1, 1, 0, 1, 0, 1, 0 } };
    const Custom kUneven{ "uneven four", 5, 4, 0, { 0 }, { 0, 0, 0, 0 }, { 0, 90, 270, 180 }, { 0, 1, 0, 1 } };
    const Custom kFive{ "five", 8, 5, 0, { 0 }, { 0, 0, 0, 0, 0 }, { 0, 216, 144, 72, 288 }, { 0, 0, 1, 0, 1 } };

    // Where each port's cylinder fires, degrees after the first's, and the cycle: the simulator's own (lay.fire), whose crank
    // counts the other way from the geometry's; a rotary's rotors by their first faces, over 1080.
    VIEW_TEST(testExhaustFiring, "exhaust.custom.firing")
    {
        const struct
        {
            const Custom& engine;
            float cycle;
            std::vector<float> fire;
        } cases[] = { { kFour, 720.0f, { 0, 180, 540, 360 } }, { kCruiser, 720.0f, { 0, 405 } }, { kRotary3, 1080.0f, { 0, 960, 840 } } };
        for (const auto& c : cases)
        {
            tee::ui::MemoryDoc doc{ customFields() };
            load(doc, c.engine);
            const ex::ExhaustBuild b = ex::resolveExhaust(doc);
            CHECK_MSG(b.cycle == c.cycle, std::string(c.engine.name) + " has a cycle of " + std::to_string(b.cycle));
            for (std::size_t i = 0; i < c.fire.size(); ++i)
                CHECK_MSG(std::fabs(b.fire[i] - c.fire[i]) < 0.01f, std::string(c.engine.name) + " port " + std::to_string(i + 1) + " fires at " + std::to_string(b.fire[i]));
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
            { kCruiser, "01", 2, "V-twin 45, 2 into 2" },
            { kW12, "010101010101", 2, "12 cylinders, 12 into 2" },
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
            set(doc, "boost.kind", 3);   // four, two a bank
            CHECK_MSG(collectors(ex::resolveExhaust(doc)) == "0110", "four turbos: " + collectors(ex::resolveExhaust(doc)));
            // no even split to be had: one collector
            load(doc, kUneven);
            set(doc, "boost.kind", 2);
            CHECK_MSG(collectors(ex::resolveExhaust(doc)) == "0000", "an uneven four: " + collectors(ex::resolveExhaust(doc)));
            load(doc, kFive);
            set(doc, "boost.kind", 2);
            CHECK_MSG(collectors(ex::resolveExhaust(doc)) == "00000", "a five: " + collectors(ex::resolveExhaust(doc)));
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
            { "twin-turbo-v8", 2, 1, 0, true },  { "one turbo", 1, 1, 0, true },      { "four turbos", 3, 1, 0, true },
            { "a supercharger, which has no turbine", 4, 1, 0, false },                { "unboosted", 0, 0, 0, false }, { "unboosted, the machine's model", 0, 1, 0, false },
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
