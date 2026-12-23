// tests/ui/views/EngineValuesTests.cpp: engineNamed() on plain values, and engineOf() on a document with no custom switch
// (the demo's); on the real Spec and the shipped builds: tests/ui/build/EngineNameTests.cpp.
#include "ViewKit.h"

#include "views/engine/EngineOf.h"

#include <string>
#include <vector>

namespace
{
    VIEW_TEST(testEngineValues, "engine.values")
    {
        // no layout, not custom: nothing is said
        const tee::EngineNamed none = tee::engineNamed({});
        CHECK(none.name.empty() && none.count == 0 && none.firingsPerTurn == 0.0);
        // a custom twin that runs; on a bank there is not, the simulator refuses it and the listed engine runs
        tee::EngineValues v;
        v.layout = 14;
        v.custom = true;
        v.cylinders = 2;
        v.pin[1] = 180.0;
        v.displacement = 0.001;
        const tee::EngineNamed twin = tee::engineNamed(v);
        CHECK_MSG(twin.custom && twin.name == "Parallel twin" && twin.count == 2, twin.name);
        v.bank[1] = 5;
        const tee::EngineNamed refused = tee::engineNamed(v);
        CHECK_MSG(!refused.custom && refused.name == "V10" && refused.count == 10 && refused.firingsPerTurn == 5.0, refused.name);
        // refused over the listed Rotary: that runs, and as no two-stroke whatever the cycle says
        v.layout = 16;
        v.twoStroke = true;
        const tee::EngineNamed rotary = tee::engineNamed(v);
        CHECK_MSG(rotary.rotary && !rotary.twoStroke && rotary.name == "Rotary" && rotary.count == 2 && rotary.chambers == 6, rotary.name);
        return 0;
    }

    VIEW_TEST(testEngineOfDemo, "engine.values.demo")
    {
        std::vector<tee::ui::FieldInfo> fields = tee::ui::demoFields(false);
        for (tee::ui::FieldInfo& f : fields)
            if (f.path == "engine.cylinders")
                f.def = 6.0;   // beside the demo's V8
        const tee::ui::MemoryDoc doc(fields);
        const tee::EngineNamed e = tee::ui::engine::engineOf(doc);
        CHECK_MSG(e.count == 6 && e.chambers == 6 && e.firingsPerTurn == 3.0 && e.name == "V8", e.name + ", " + std::to_string(e.count));
        return 0;
    }
}
