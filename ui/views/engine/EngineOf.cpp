// ui/views/engine/EngineOf.cpp: see EngineOf.h.
#include "views/engine/EngineOf.h"

#include "views/engine/EngineModel.h"

#include <cmath>
#include <string>

namespace tee::ui::engine
{
    EngineNamed engineOf(const FieldDoc& doc)
    {
        const auto value = [&](const char* path, double absent, int i = -1) {
            const int f = doc.find(i < 0 ? std::string(path) : std::string(path) + "[" + std::to_string(i) + "]");
            return f < 0 ? absent : doc.get(f);
        };
        const auto whole = [&](const char* path, int absent, int i = -1) {
            return static_cast<int>(std::lround(value(path, absent, i)));
        };
        EngineValues v;
        const Layout dial = dialLayoutOf(doc);
        v.layout = dial.empty() ? -1 : presetByName(dial.name);
        v.custom = value("engine.custom", 0.0) >= 0.5;
        v.cylinders = whole("engine.cylinders", 1);
        v.rotors = whole("engine.rotors", 0);
        v.twoStroke = value("engine.cycle", 0.0) >= 0.5;
        v.tsCylinders = whole("engine.tsCylinders", 1);
        v.bore = value("engine.bore", 0.0);
        v.stroke = value("engine.stroke", 0.0);
        v.displacement = value("engine.displacement", v.displacement);
        for (int b = 0; b < static_cast<int>(v.bankAngle.size()); ++b)
            v.bankAngle[static_cast<std::size_t>(b)] = value("engine.bankAngle", 0.0, b);
        for (int c = 0; c < static_cast<int>(v.pin.size()); ++c)
        {
            const auto i = static_cast<std::size_t>(c);
            v.bank[i] = whole("engine.bank", 0, c);
            v.pin[i] = value("engine.pin", 0.0, c);
            v.fireRev[i] = whole("engine.fireRev", 0, c);
        }
        EngineNamed e = engineNamed(v);
        // a document with no custom switch (the demo's, a test's) states its cylinders and its bore beside its layout
        if (doc.find("engine.custom") < 0)
        {
            const EngineSize size = sizeOf(doc);
            e.twoStroke = twoStrokeRuns(doc);
            e.count = size.count;
            e.chambers = e.rotary ? 3 * e.count : e.count;
            e.firingsPerTurn = e.rotary || e.twoStroke ? e.count : 0.5 * e.count;
            e.litres = size.total;
            e.name = dial.name;
        }
        return e;
    }
}
