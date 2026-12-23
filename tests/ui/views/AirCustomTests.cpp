// tests/ui/views/AirCustomTests.cpp: AIR over a custom engine (engine.custom): the runners of the engine the simulator runs
// (sim/engine.fm customLayout(); sim/intake/intake.fm runners()), not of the layout dial's. What is expected is the running
// simulator's own, read from content/builds (docs/handoffs/iex.md): its ports, a runner's area, its litres.
#include "ViewKit.h"

#include "views/air/AirDemo.h"
#include "views/air/AirModel.h"
#include "views/air/AirWorkspace.h"

#include <algorithm>
#include <cmath>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace
{
    using namespace tee::test::views;
    namespace air = tee::ui::air;
    using Sets = std::vector<std::pair<std::string, double>>;

    std::vector<tee::ui::FieldInfo> fields()
    {
        std::vector<tee::ui::FieldInfo> out = air::airDemoFields();
        const auto add = [&](const std::string& path, double lo, double hi, double def) {
            std::erase_if(out, [&](const tee::ui::FieldInfo& f) { return f.path == path; });
            tee::ui::FieldInfo f;
            f.path = path;
            f.label = path;
            f.min = lo;
            f.max = hi;
            f.def = def;
            out.push_back(f);
        };
        add("engine.custom", 0, 1, 0);
        add("engine.cylinders", 1, 16, 8);
        add("engine.rotors", 0, 4, 0);
        add("engine.bore", 0, 0.3, 0);
        add("engine.stroke", 0, 0.3, 0);
        add("engine.boreStroke", 0.5, 2, 1);
        add("engine.cycle", 0, 1, 0);
        add("engine.tsCylinders", 1, 4, 1);
        for (int i = 0; i < 16; ++i)
        {
            const std::string at = "[" + std::to_string(i) + "]";
            if (i < 4)
                add("engine.bankAngle" + at, -360, 360, 0);
            add("engine.bank" + at, 0, 3, 0);
            add("engine.pin" + at, 0, 720, 0);
            add("engine.fireRev" + at, 0, 1, 0);
        }
        return out;
    }

    void setAll(tee::ui::FieldDoc& doc, const Sets& sets)
    {
        for (const auto& [path, v] : sets)
        {
            const int f = doc.find(path);
            CHECK_MSG(f >= 0, "no field " + path);
            if (f >= 0)
                doc.set(f, v);
        }
    }
    void each(Sets& out, const char* path, const std::vector<double>& v)
    {
        for (std::size_t i = 0; i < v.size(); ++i)
            out.push_back({ std::string(path) + "[" + std::to_string(i) + "]", v[i] });
    }

    // content/builds/engines/v16-45, rotary-3, bike-triple and archetypes/twin-cam-roadster-18
    Sets v16()
    {
        Sets out{ { "engine.custom", 1 }, { "engine.cylinders", 16 }, { "engine.displacement", 0.00576 } };
        each(out, "engine.bankAngle", { -22.5, 22.5 });
        each(out, "engine.bank", { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 });
        each(out, "engine.pin", { 337.5, 157.5, 247.5, 67.5, 67.5, 247.5, 157.5, 337.5, 337.5, 157.5, 247.5, 67.5, 67.5, 247.5, 157.5, 337.5 });
        each(out, "engine.fireRev", { 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1 });
        return out;
    }
    Sets rotary3()
    {
        Sets out{ { "engine.custom", 1 }, { "engine.cylinders", 3 }, { "engine.rotors", 3 }, { "engine.displacement", 0.00576 } };
        each(out, "engine.pin", { 0, 240, 120 });
        return out;
    }
    Sets triple()
    {
        Sets out{ { "engine.layout", 7 }, { "engine.custom", 1 }, { "engine.cylinders", 3 } };
        each(out, "engine.pin", { 0, 120, 240 });
        each(out, "engine.fireRev", { 0, 0, 1 });
        return out;
    }
    Sets roadster()
    {
        Sets out{ { "engine.layout", 5 }, { "engine.custom", 1 }, { "engine.cylinders", 4 }, { "engine.displacement", 0.0018396 },
                  { "engine.boreStroke", 0.9765 }, { "engine.bore", 0.083 }, { "engine.stroke", 0.085 } };
        each(out, "engine.pin", { 0, 180, 180, 0 });
        each(out, "engine.fireRev", { 0, 1, 0, 1 });
        return out;
    }

    VIEW_TEST(testAirCustom, "air.custom")
    {
        Sets bike = triple();
        bike.insert(bike.end(), { { "engine.displacement", 0.0007655 }, { "engine.bore", 0.078 }, { "engine.stroke", 0.0534 } });
        const struct
        {
            const char* name;
            Sets sets;
            int runners;
            double area, litres;       // the running simulator's: intk.run[0].area (m^2), vTotal
            const char* says;
        } cases[] = {
            { "v16-45", v16(), 16, 1.829979e-3, 5.7600, "V16 5.8 L" },
            { "rotary-3", rotary3(), 3, 2.493386e-3, 5.7600, "3 rotors 8.6 L" },
            { "bike-triple", bike, 3, 1.872809e-3, 0.7655, "Inline 3 0.8 L" },
            { "twin-cam-roadster-18", roadster(), 4, 2.120608e-3, 1.8396, "Inline 4 1.8 L" },
            { "a listed V8", { { "engine.displacement", 0.00576 } }, 8, 2.904911e-3, 5.7600, "V8 crossplane 5.8 L" },
        };
        for (const auto& c : cases)
        {
            tee::ui::MemoryDoc doc{ fields() };
            setAll(doc, c.sets);
            const air::AirBuild b = air::resolveAir(doc);
            CHECK_MSG(b.cylinders == c.runners, std::string(c.name) + " has " + std::to_string(b.cylinders) + " runners");
            CHECK_MSG(std::fabs(b.runnerArea / c.area - 1.0) < 0.002, std::string(c.name) + " has runners of " + std::to_string(b.runnerArea * 1e6) + " mm^2");
            CHECK_MSG(std::fabs(b.displacement * 1000.0 / c.litres - 1.0) < 0.002, std::string(c.name) + " is of " + std::to_string(b.displacement * 1000.0) + " L");
            CHECK_MSG(b.sentence().rfind(c.says, 0) == 0, std::string(c.name) + ": " + b.sentence());
        }
        {
            // a geometry the simulator refuses (every pin 0: they fire together) runs the dial's engine, at its own size
            tee::ui::MemoryDoc doc{ fields() };
            setAll(doc, { { "engine.layout", 0 }, { "engine.custom", 1 }, { "engine.cylinders", 8 }, { "engine.bore", 0.04 }, { "engine.stroke", 0.1333 } });
            const air::AirBuild b = air::resolveAir(doc);
            CHECK_MSG(b.cylinders == 1 && b.sentence().rfind("Single 0.2 L", 0) == 0, b.sentence());
            // and a two-stroke has its own cylinders' too, whatever the dial's
            setAll(doc, roadster());
            setAll(doc, { { "engine.layout", 0 } });
            CHECK(air::resolveAir(doc).cylinders == 4);
            setAll(doc, { { "engine.cycle", 1 }, { "engine.tsCylinders", 3 } });
            CHECK_MSG(air::resolveAir(doc).cylinders == 3, "a two-stroke has " + std::to_string(air::resolveAir(doc).cylinders));
            // even where its crank's geometry is refused (every pin 0)
            Sets still;
            each(still, "engine.pin", { 0, 0, 0, 0 });
            each(still, "engine.fireRev", { 0, 0, 0, 0 });
            setAll(doc, still);
            CHECK_MSG(air::resolveAir(doc).cylinders == 3, "a refused one's two-stroke has " + std::to_string(air::resolveAir(doc).cylinders));
        }
        return 0;
    }

    // On the stage: sixteen runners into the head at the frame's two stages, each a line of its own (counted at the head).
    VIEW_TEST(testAirCustomStage, "air.custom.stage")
    {
        for (const auto& size : { std::pair<int, int>{ 696, 574 }, std::pair<int, int>{ 1128, 874 } })
            for (const bool own : { true, false })
            {
                tee::ui::DemoRig demo(2.0);
                tee::ui::MemoryDoc doc{ fields() };
                setAll(doc, own ? v16() : Sets{});
                tee::ui::WorkspaceContext ctx{ doc, demo.engine, demo.engine, demo.engine, demo.units, demo.selection, demo.app };
                const std::unique_ptr<tee::ui::Workspace> ws = tee::ui::makeAirWorkspace(ctx);
                funkgui::HeadlessHost host(*ws, 0, 1.0f);
                host.resize(size.first, size.second);
                ws->place({ 0.0f, 0.0f, static_cast<float>(size.first), static_cast<float>(size.second) });
                host.tick(30);
                // the runners' last pieces, all ending at the head, the furthest right of any line of the row
                std::vector<funkgui::Prim> lines;
                float head = 0.0f;
                for (const funkgui::Prim& q : TEE_DRAW(host).prims)
                    if (static_cast<int>(q.d2[2]) == static_cast<int>(funkgui::PrimKind::segment) && q.y1 < 0.36f * static_cast<float>(size.second)
                        && q.y1 - q.y0 < 40.0f)
                    {
                        lines.push_back(q);
                        head = std::max(head, q.x1);
                    }
                std::set<int> at;
                for (const funkgui::Prim& q : lines)
                    if (q.x1 > head - 0.5f)
                        at.insert(static_cast<int>(std::lround(q.y0 + q.y1)));
                CHECK_MSG(at.size() == (own ? 16u : 8u), std::to_string(at.size()) + " runners at the head, " + std::to_string(size.first));
                picture("air.custom." + std::string(own ? "v16." : "v8.") + std::to_string(size.first), host);
            }
        return 0;
    }
}
