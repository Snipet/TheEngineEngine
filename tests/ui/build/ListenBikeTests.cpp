// tests/ui/build/ListenBikeTests.cpp: LISTEN on a motorcycle, the real engine heard from each camera (VER-E's find,
// docs/handoffs/ver-e.md, section 8). A bike is short: its sources stand close by the rider, and the listener's own word lay
// over EXHAUST L from the DRIVER's place, and at full throttle over the engine's from the ENGINE BAY; from the TRACKSIDE in
// the TUNNEL the plan's edge cut it.
#include "build/EngineRig.h"

#include "TextInk.h"

#include "views/listen/ListenWorkspace.h"

#include <algorithm>
#include <cmath>

namespace
{
    using namespace tee::test::build;

    // Fails under: ListenWorkspace::drawPlan putting the listener's word on the other side without asking whether that is free;
    // leaving the word out; taking a place past the plan's edge, or the farthest free one; a source's name cut by the plan's
    // edge where a whole place is free, or lost to another's that moved into its place.
    BUILD_TEST(listenBike, "build.listen.bike")
    {
        PlayedEngine engine(rig);
        CHECK_MSG(engine.player != nullptr, engine.error);
        if (engine.player == nullptr)
            return 0;
        float farthest = 0.0f;
        for (const char* const bike : { "bike-adventure-twin", "bike-cruiser", "bike-naked-twin" })
        {
            tee::Build build(rig.sim->fields());
            std::vector<std::string> notes;
            CHECK_MSG(build.loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / (std::string(bike) + ".json"), tee::BuildPart::Whole, notes, engine.error),
                      engine.error);
            CHECK(engine.start(build, bike));
            tee::ui::BuildDoc doc(build);
            tee::ui::Units units;
            tee::ui::AppFrame frame(doc, units, engine.telemetry, tee::ui::buildServices(build, TEE_UI_BUILDS_DIR, rig.user, {}));
            funkgui::HeadlessHost host(frame, 0, 2.0f);
            frame.show(frame.find("listen"));
            host.tick(20);
            // The places' eight cameras but the free one, then the reference's five views (sound.model 1, 0).
            const int model = doc.find("sound.model");
            CHECK(model >= 0);
            const char* const heard[] = { "TAILPIPE", "REAR", "SIDE", "ENGINE BAY", "DRIVER", "TRACKSIDE", "CHASE",
                                          "EXHAUST", "REAR", "SIDE", "ENGINE", "CABIN" };
            for (std::size_t i = 0; i < std::size(heard); ++i)
            {
                const char* const camera = heard[i];
                doc.set(model, i < 7 ? 1.0 : 0.0);
                doc.set(doc.find("sound.place"), i == 5 ? 3.0 : i == 0 ? 2.0 : 0.0);   // (the TUNNEL; the STREET, whose words crowd it)
                engine.player->controls().throttle = i == 3 ? 1.0f : 0.0f;
                host.tick(5);
                bool pressed = false;
                for (const funkgui::A11yItem& it : host.accessibility())
                    if (it.title == camera && it.visible && !pressed)
                    {
                        host.click(it.bounds.centreX(), it.bounds.centreY());
                        pressed = true;
                    }
                CHECK_MSG(pressed, camera);
                host.moveTo(2.0f, 2.0f);
                CHECK(engine.follow(build, bike));
                engine.run(i == 0 || i == 3 || i == 7 ? 300 : 80);   // (the levels settle after a change of model or throttle)
                host.tick(5);
                TEE_DRAW(host);   // (the values this mode shows are asked for at its first picture, and read at the next run)
                engine.run(5);
                for (const auto& [w, h] : { std::pair{ 1100, 700 }, std::pair{ 1440, 900 } })
                {
                    host.resize(w, h);
                    host.tick(10);
                    const funkgui::PrimList& list = TEE_DRAW(host);
                    const std::string at = std::string(bike) + ", " + camera + ", " + std::to_string(w) + " wide: ";
                    const std::string why = tee::test::inkOverInk(list, frame.stageRect());
                    CHECK_MSG(why.empty(), at + why);
                    const funkgui::Point point = static_cast<const tee::ui::ListenWorkspace&>(frame.current()).listenerPx();
                    bool said = false, named = false;
                    for (const tee::test::InkWord& word : tee::test::inkWords(list))
                    {
                        // The longest source's name, the engine's joined with those that stand with it: there, and whole.
                        if (word.text.find("TURBO") != std::string::npos)
                        {
                            named = true;
                            CHECK_MSG(word.text.rfind("ENGINE, TURBO", 0) == 0 && word.text.ends_with("TANK"), at + "a source's name is cut to \"" + word.text + "\"");
                        }
                        if (word.text != std::string("LISTENER, ") + camera)
                            continue;
                        said = true;
                        const float dx = std::max({ word.x0 - point.x, point.x - word.x1, 0.0f }), dy = std::max({ word.y0 - point.y, point.y - word.y1, 0.0f });
                        farthest = std::max(farthest, std::hypot(dx, dy));
                    }
                    CHECK_MSG(said, at + "the listener has no word");
                    // (In one view, on two of them, no place by the engine's dot is free, nor was before the listener's word moved:
                    // the crowd's quietest is a dot alone.)
                    if (!(w == 1100 && i == 0 && std::string(bike) != "bike-naked-twin"))
                        CHECK_MSG(named, at + "the engine has no name");
                }
            }
        }
        // Its word is the nearest free place: by its point wherever it stands.
        CHECK_MSG(farthest < 32.0f, "the listener's word is " + std::to_string(farthest) + " px from its point");
        std::printf("  the listener's word at most %.0f px from its point\n", static_cast<double>(farthest));
        return 0;
    }
}
