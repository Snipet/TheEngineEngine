// tests/ui/build/TextOverTests.cpp: no word lies over another, on any page, at any of five window sizes, over the shipped
// builds with their engines started (IE-1; the lead's ruling, 22 Dec, on VER-G's probe: docs/handoffs/ver-g.md, section 10).
// The stages' own text checks run over the demo engine, which has no second axle, no W and no cold oil: they saw none of
// the fourteen places the probe found.
//
//   frame.text.over.N.pictures   nightly (ui.frame.text.over.N.pictures), a sixth of content/builds each: every file that
//       loads as a build, idling and at full throttle, the eleven pages, the five sizes; idling, in imperial units too, at
//       two sizes; LISTEN from seven of its cameras, each build in one of the places, the engine heard from there; on some of
//       the builds each small button of a stage pressed, at two sizes.
//   frame.text.over              ui.build's: the builds that showed the most, at full throttle in the smallest window.
//
// And no word lies across the edge of a card or a small box (FP and VER-E, 24 Dec; TextInk.h's textPast), but those kAcross names.
// What counts is tests/ui/TextInk.h's: more than the glyphs' antialiased edge. A word that something opaque hides counts too
// (CAR's CENTRE box over REAR did: kMeant names the one that is meant).
// PROVES NOTHING of a place that only some moments show: the compressor's number over CHOKE on AIR's map (VER-G's T14) was met
// in one run and in none after, before it was mended, for the point moves with the engine. AIR's own case holds that one.
// NOT LOOKED AT: a word that is gone (the over.* cases ask that for their own); oil and coolant hot, the car moving, a gear
// in, a launch, a wheel slipping, the engine stopped; a card, the chat or a tooltip open, a handle held; the inspector's
// other pages; widths between the five; the demo engine's stages; the pilots.
// TEE_TEXT_BUILD=<part of a file's name> looks at those builds alone; TEE_TEXT_PAGE=<id> at one page.
#include "build/EngineRig.h"

#include "TextInk.h"

#include <algorithm>
#include <cstdlib>
#include <map>
#include <set>

namespace
{
    using tee::test::build::PlayedEngine;
    using tee::test::build::Rig;

    struct Size { int w, h; };
    constexpr Size kSizes[] = { { 1100, 700 }, { 1280, 800 }, { 1440, 900 }, { 1600, 1000 }, { 1920, 1080 } };

    // Words meant to hide others: TUNE's notice over a map not baked yet, opaque, over the map's numbers (its lines, as they
    // break at each width). Only where they do hide them.
    struct Meant { const char* page; const char* words; };
    constexpr Meant kMeant[] = { { "tune", "NOTBAKED:" }, { "tune", "itsstateisoverthemap" } };

    // Words meant to lie across a box's edge, each by its page and its name, its digits apart: another is a find. LISTEN's
    // names and levels of the sources over the car seen from above, which is drawn as a box; ENGINE's spark, by its plug and
    // over the piston's crown. (One of these past its card itself is not seen here.)
    struct Across { const char* page; const char* words; };
    constexpr Across kAcross[] = {
        { "engine", "SPARK" },
        { "listen", "EXHAUST L" }, { "listen", "EXHAUST R" }, { "listen", "EXHAUST L, EXHAUST R" }, { "listen", "INTAKE" },
        { "listen", "ENGINE, TURBO" }, { "listen", "ENGINE, TURBO, TYRES, TANK" }, { "listen", "ENGINE, TURBO, TYRES, WIND, TANK" },
        { "listen", "INTAKE, ENGINE, TURBO, AXLE" }, { "listen", "WIND, GEARBOX" }, { "listen", "TYRES" }, { "listen", "TANK" },
        { "listen", "EXHAUST L, EXHAUST R, INTAKE, ENGINE, TURBO, TYRES, WIND, # MORE" },
        { "listen", "EXHAUST L, EXHAUST R, INTAKE, ENGINE, TURBO, TYRES, WIND, GEARBOX, AXLE, TANK" },
        { "listen", "# dB" }, { "listen", "-# dB" }, { "listen", "# m" }, { "listen", "WINDOW #% OPEN" },
        { "listen", "LISTENER, TAILPIPE" }, { "listen", "LISTENER, REAR" }, { "listen", "LISTENER, SIDE" },
        { "listen", "LISTENER, ENGINE BAY" }, { "listen", "LISTENER, DRIVER" }, { "listen", "LISTENER, TRACKSIDE" },
        { "listen", "LISTENER, CHASE" }, { "listen", "LISTENER, EXHAUST" } };

    std::string only(const char* variable)
    {
        const char* v = std::getenv(variable);
        return v != nullptr ? v : "";
    }

    // Every page over `files`, the finds told once each: by page, size and words, their digits apart. Not `all`: at full
    // throttle in the smallest window alone.
    void look(Rig& rig, const std::vector<std::filesystem::path>& files, bool all)
    {
        PlayedEngine engine(rig);
        CHECK_MSG(engine.player != nullptr, engine.error);
        if (engine.player == nullptr)
            return;

        struct Find { tee::test::InkOver over; std::string build; int frames = 0; };
        std::map<std::string, Find> finds;
        struct Past { tee::test::InkPast word; std::string build; int frames = 0; };
        std::map<std::string, Past> pasts;
        int frames = 0, builds = 0, others = 0;
        const auto see = [&](const funkgui::PrimList& list, const std::string& page, const std::string& build) {
            ++frames;
            for (const tee::test::InkOver& o : tee::test::textOver(list, true))
            {
                if (o.hidden && std::any_of(std::begin(kMeant), std::end(kMeant), [&](const Meant& m) {
                        return page.rfind(m.page, 0) == 0 && (o.a.find(m.words) != std::string::npos || o.b.find(m.words) != std::string::npos);
                    }))
                    continue;
                std::string key = page + ": ";
                for (const char c : o.a + "|" + o.b)
                    if (c < '0' || c > '9')
                        key += c;
                    else if (key.back() != '#')
                        key += '#';
                Find& f = finds[key];
                ++f.frames;
                if (o.px > f.over.px)
                    f.over = o, f.build = build;
            }
            // and across the edge of a card, or of a small box, a drawn part's block, a button, a chip (frame.text.past has the
            // cards of every build before a start)
            for (const tee::test::InkPast& w : tee::test::textPast(list, 20.0f, 12.0f))
            {
                std::string name;
                for (const char c : w.text)
                    if (c < '0' || c > '9')
                        name += c;
                    else if (name.empty() || name.back() != '#')
                        name += '#';
                if (std::any_of(std::begin(kAcross), std::end(kAcross), [&](const Across& a) { return page.rfind(a.page, 0) == 0 && name == a.words; }))
                    continue;
                Past& f = pasts[page + ": " + name];
                ++f.frames;
                if (w.px > f.word.px)
                    f.word = w, f.build = build;
            }
        };

        const std::string page = only("TEE_TEXT_PAGE"), one = only("TEE_TEXT_BUILD");
        std::size_t at = 0;
        for (const std::filesystem::path& file : files)
        {
            const std::string name = file.stem().string();
            if (name.find(one) == std::string::npos)
                continue;
            tee::Build build(rig.sim->fields());
            std::vector<std::string> notes;
            // (a file of one part of a build is no build of its own: counted, not looked at)
            if (!build.loadFile(file, tee::BuildPart::Whole, notes, engine.error) || !engine.start(build, name))
            {
                ++others;
                continue;
            }
            const bool press = all && at % 12 == 0;
            const std::size_t place = at++ % 5;
            ++builds;

            tee::ui::BuildDoc doc(build);
            tee::ui::Units units;
            const std::vector<tee::ui::WorkspaceSlot> slots = tee::ui::defaultSlots();
            tee::ui::AppFrame frame(doc, units, engine.telemetry, tee::ui::buildServices(build, TEE_UI_BUILDS_DIR, rig.user, {}), nullptr, nullptr, slots);
            funkgui::HeadlessHost host(frame, 0, 2.0f);
            for (const float throttle : { 0.0f, 1.0f })
            {
                if (!all && throttle == 0.0f)
                    continue;
                engine.player->controls().throttle = throttle;
                engine.run(130);
                const std::string state = name + (throttle > 0.0f ? ", full throttle" : ", idling");
                for (std::size_t s = 0; s < (all ? std::size(kSizes) : 1); ++s)
                {
                    const Size& size = kSizes[s];
                    const std::string window = " " + std::to_string(size.w) + "x" + std::to_string(size.h);
                    host.resize(size.w, size.h);
                    for (const tee::ui::WorkspaceSlot& slot : slots)
                    {
                        const std::string id = slot.id;
                        if (!page.empty() && page != id)
                            continue;
                        frame.show(frame.find(id));
                        host.tick(s == 0 ? 14 : 8);
                        see(TEE_DRAW(host), id + window, state);
                        if (!press || throttle > 0.0f || (s != 0 && s != 3) || id == "garage")
                            continue;
                        // Each small button of the stage, once, by its title (a press may change which there are).
                        const funkgui::Rect stage = frame.workspace(frame.find(id)).stage();
                        const auto button = [&](const funkgui::A11yItem& it) {
                            return (it.role == funkgui::A11yRole::button || it.role == funkgui::A11yRole::toggleButton
                                    || it.role == funkgui::A11yRole::radioButton)
                                && it.visible && it.bounds.h > 0.0f && it.bounds.h <= 28.0f
                                && stage.contains({ it.bounds.centreX(), it.bounds.centreY() });
                        };
                        std::set<std::string> titles;
                        for (const funkgui::A11yItem& it : host.accessibility())
                            if (button(it))
                                titles.insert(it.title);
                        for (const std::string& title : titles)
                        {
                            const std::vector<funkgui::A11yItem> now = host.accessibility();
                            const auto it = std::find_if(now.begin(), now.end(), [&](const funkgui::A11yItem& i) { return i.title == title && button(i); });
                            if (it == now.end())
                                continue;
                            host.click(it->bounds.centreX(), it->bounds.centreY());
                            host.moveTo(2.0f, 2.0f);   // (off it: its help would cover what is under it)
                            CHECK(engine.follow(build, name));   // (a button may change the build: the engine hears it)
                            engine.run(20);
                            host.tick(10);
                            see(TEE_DRAW(host), id + window, state + ", " + title + " pressed");
                        }
                    }
                }
                if (!all || throttle > 0.0f)
                    continue;
                // Imperial units: other numbers, other widths.
                using tee::ui::Quantity;
                const std::pair<Quantity, const char*> imperial[] = {
                    { Quantity::length, "in" }, { Quantity::pressure, "psi" }, { Quantity::temperature, "F" }, { Quantity::speed, "mph" },
                    { Quantity::volume, "ci" }, { Quantity::torque, "lb.ft" }, { Quantity::power, "hp" }, { Quantity::mass, "lb" } };
                const tee::ui::Units metric = units;
                for (const auto& [quantity, unit] : imperial)
                    units.choose(quantity, unit);
                for (const std::size_t s : { std::size_t{ 0 }, std::size_t{ 3 } })
                {
                    host.resize(kSizes[s].w, kSizes[s].h);
                    for (const tee::ui::WorkspaceSlot& slot : slots)
                        if (const std::string id = slot.id; page.empty() || page == id)
                        {
                            frame.show(frame.find(id));
                            host.tick(14);
                            see(TEE_DRAW(host), id + " " + std::to_string(kSizes[s].w) + "x" + std::to_string(kSizes[s].h), state + ", imperial");
                        }
                }
                units = metric;
                // LISTEN heard from each camera but the free one: the listener goes where the engine puts it, so the engine runs
                // before the picture.
                if (!page.empty() && page != "listen")
                    continue;
                const int model = doc.find("sound.model"), camera = doc.find("sound.camera"), where = doc.find("sound.place");
                CHECK(model >= 0 && camera >= 0 && where >= 0);
                const double was[3] = { doc.get(model), doc.get(camera), doc.get(where) };
                doc.set(model, 1.0);
                doc.set(where, static_cast<double>(place));
                frame.show(frame.find("listen"));
                for (int c = 0; c < 7; ++c)
                {
                    doc.set(camera, c);
                    CHECK(engine.follow(build, name));
                    engine.run(40);
                    for (const std::size_t s : { std::size_t{ 0 }, std::size_t{ 3 } })
                    {
                        host.resize(kSizes[s].w, kSizes[s].h);
                        host.tick(10);
                        see(TEE_DRAW(host), "listen " + std::to_string(kSizes[s].w) + "x" + std::to_string(kSizes[s].h),
                            state + ", camera " + std::to_string(c) + ", place " + std::to_string(place));
                    }
                }
                doc.set(model, was[0]);
                doc.set(camera, was[1]);
                doc.set(where, was[2]);
                CHECK(engine.follow(build, name));
            }
        }
        for (const auto& [key, f] : finds)
            CHECK_MSG(false, key.substr(0, key.find(':')) + ", " + f.build + ": " + f.over.words() + ", in " + std::to_string(f.frames) + " frames");
        for (const auto& [key, f] : pasts)
            CHECK_MSG(false, key.substr(0, key.find(':')) + ", " + f.build + ": " + f.word.words() + ", in " + std::to_string(f.frames) + " frames");
        std::printf("  %d builds (%d files more are none), %d frames looked at, %zu places\n", builds, others, frames, finds.size());
        CHECK_MSG(builds > 0 && frames > 0, "nothing was looked at");
    }

    void lookAtSixth(Rig& rig, std::size_t part)
    {
        std::vector<std::filesystem::path> all, mine;
        for (const auto& e : std::filesystem::recursive_directory_iterator(TEE_UI_BUILDS_DIR))
            if (e.path().extension() == ".json")
                all.push_back(e.path());
        std::sort(all.begin(), all.end());
        for (std::size_t i = part - 1; i < all.size(); i += 6)
            mine.push_back(all[i]);
        look(rig, mine, true);
    }
    BUILD_TEST(textOver1, "frame.text.over.1.pictures") { lookAtSixth(rig, 1); return 0; }
    BUILD_TEST(textOver2, "frame.text.over.2.pictures") { lookAtSixth(rig, 2); return 0; }
    BUILD_TEST(textOver3, "frame.text.over.3.pictures") { lookAtSixth(rig, 3); return 0; }
    BUILD_TEST(textOver4, "frame.text.over.4.pictures") { lookAtSixth(rig, 4); return 0; }
    BUILD_TEST(textOver5, "frame.text.over.5.pictures") { lookAtSixth(rig, 5); return 0; }
    BUILD_TEST(textOver6, "frame.text.over.6.pictures") { lookAtSixth(rig, 6); return 0; }

    BUILD_TEST(textOverQuick, "frame.text.over")
    {
        const char* const kBuilds[] = { "diesel-v8-truck", "boxer-four-turbo-unequal", "straight-six-twin-turbo-30", "w16" };
        std::vector<std::filesystem::path> files;
        for (const auto& e : std::filesystem::recursive_directory_iterator(TEE_UI_BUILDS_DIR))
            if (e.path().extension() == ".json" && e.path().string().find("parts") == std::string::npos)
                for (const char* const b : kBuilds)
                    if (e.path().stem() == b)
                        files.push_back(e.path());
        std::sort(files.begin(), files.end());
        CHECK_MSG(files.size() == std::size(kBuilds), std::to_string(files.size()) + " of the builds are there");
        look(rig, files, false);
        return 0;
    }
}
