// tests/shell/frame/GarageLibraryTest.cpp: the GARAGE workspace's Library as the shell implements it
// (app/GarageLibrary.h) over the simulator's document (sim/engine.fm), the shipped builds (content/builds, its parts'
// folders too) and a user's folder of the test's own: list, parts, values, current, load whole and a part, save,
// save as, duplicate, delete, revert, unsaved, notes; and a shipped build never written or deleted.
#include "GarageLibrary.h"

#include "files/BuildFiles.h"
#include "player/SimAdapter.h"
#define TEE_REGISTER_SHARED_SIM
#include "support/SharedSim.h"
#include "tee/Fields.h"
#include "tee/Program.h"
#include "tee/Schema.h"
#include "tee/Sim.h"
#include "tee/SimHost.h"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <chrono>
#include <memory>
#include <thread>
#include <string>
#include <vector>

using namespace tee;
namespace fs = std::filesystem;
using ui::garage::Part;

namespace
{
    const ui::garage::BuildSummary* byFile(const app::GarageLibrary& lib, const fs::path& file)
    {
        for (const auto& b : lib.builds())
            if (fs::path(b.id).filename() == file.filename() && fs::path(b.id).parent_path().filename() == file.parent_path().filename())
                return &b;
        return nullptr;
    }

    double valueOf(const ui::garage::BuildSummary& b, const std::string& path)
    {
        for (const auto& v : b.values)
            if (v.path == path && !v.v.empty())
                return v.v[0];
        return -1e30;
    }
}

TEST_CASE("shell: the garage's library over the builds on disk", "[shell][files][garage]")
{
    const fs::path user = fs::path(TEE_SOURCE_DIR) / "out" / "shell" / "files" / "garage-user";
    std::error_code ec;
    fs::remove_all(user, ec);
    const fs::path shipped = fs::path(TEE_SOURCE_DIR) / "content" / "builds";

    player::SimAdapter::Options o;
    o.directory = fs::path(TEE_SOURCE_SIM_DIR);
    std::string errors;
    const std::unique_ptr<player::SimAdapter> sim = test::sharedAdapter(errors, o);
    INFO(errors);
    REQUIRE(sim != nullptr);
    tee::Build& build = sim->build();
    files::BuildFile doc(build);
    {
        app::GarageLibrary lib(doc, std::shared_ptr<Sim>(), shipped, user);

        // the shipped builds and parts, each with what its file sets
        REQUIRE(lib.builds().size() >= 30);
        const auto* v8 = byFile(lib, shipped / "v8.json");
        REQUIRE(v8 != nullptr);
        CHECK(v8->part == Part::whole);
        CHECK_FALSE(v8->user);
        CHECK_FALSE(v8->current);
        CHECK_FALSE(v8->values.empty());
        const auto* cam = byFile(lib, shipped / "cams" / "race.json");
        REQUIRE(cam != nullptr);
        CHECK(cam->part == Part::engine);          // the valve section alone: the engine's part
        CHECK(cam->name == "Race cam");
        // (its fields are the lab valvetrain's, not in sim/engine.fm yet: it sets nothing this program knows)
        const auto* six = byFile(lib, shipped / "engines" / "ref-10-inline-6.json");
        REQUIRE(six != nullptr);
        CHECK(six->part == Part::engine);
        CHECK(valueOf(*six, "engine.cylinders") == 6.0);
        const auto* car = byFile(lib, shipped / "cars" / "rwd-v8-coupe.json");
        REQUIRE(car != nullptr);
        CHECK(car->part == Part::car);
        const std::string camId = cam->id, sixId = six->id, carId = car->id, v8Id = v8->id;

        // a whole build: the document's file, current, clean
        std::string error;
        REQUIRE(lib.load(v8Id, Part::whole, error));
        CHECK(doc.file() == fs::path(v8Id));
        CHECK_FALSE(lib.unsaved());
        CHECK(byFile(lib, shipped / "v8.json")->current);
        // a part's file is not a whole build
        CHECK_FALSE(lib.load(camId, Part::whole, error));

        // a straight six's layout into this build: the fields its file sets and nothing else (not the compression,
        // the boost or the car, which the file does not name); unsaved; still the v8 current
        const double compression = build.get("engine.compression");
        const double boost = build.get("boost.level");
        REQUIRE(build.get("engine.cylinders") != 6.0);
        REQUIRE(lib.load(sixId, Part::engine, error));
        CHECK(build.get("engine.cylinders") == 6.0);
        CHECK(build.get("engine.compression") == compression);
        CHECK(build.get("boost.level") == boost);
        CHECK(lib.unsaved());
        CHECK(byFile(lib, shipped / "v8.json")->current);
        // the current one's values are the document's
        CHECK(valueOf(*byFile(lib, shipped / "v8.json"), "engine.cylinders") == 6.0);
        // one undo step
        REQUIRE(build.undo());
        CHECK_FALSE(lib.unsaved());
        REQUIRE(build.redo());

        // a shipped build is not written over; save as makes the user's, current and clean
        CHECK_FALSE(lib.save(error));
        REQUIRE(lib.saveAs("V8 race cam", error));
        INFO(error);
        CHECK(doc.file() == user / "V8 race cam.json");
        CHECK_FALSE(lib.unsaved());
        const auto* mine = byFile(lib, user / "V8 race cam.json");
        REQUIRE(mine != nullptr);
        CHECK(mine->user);
        CHECK(mine->current);
        CHECK(mine->name == "V8 race cam");

        // notes, saved over its own file
        lib.setNotes("with the race cam");
        CHECK(lib.unsaved());
        CHECK(lib.notes() == "with the race cam");
        REQUIRE(lib.save(error));
        CHECK_FALSE(lib.unsaved());

        // revert: back to the file
        REQUIRE(build.set("engine.compression", compression + 2.0));
        CHECK(lib.unsaved());
        REQUIRE(lib.revert(error));
        CHECK(build.get("engine.compression") == compression);
        CHECK_FALSE(lib.unsaved());

        // the car into this build
        REQUIRE(lib.load(carId, Part::car, error));
        CHECK(lib.unsaved());

        // duplicate (named "<name> copy", numbered when taken) and delete; a shipped one is not deleted
        std::string copy, copy2;
        REQUIRE(lib.duplicate(v8Id, copy, error));
        REQUIRE(lib.duplicate(v8Id, copy2, error));
        CHECK(copy != copy2);
        CHECK(fs::path(copy2).stem().string().find("copy 2") != std::string::npos);
        const auto* c = byFile(lib, fs::path(copy));
        REQUIRE(c != nullptr);
        CHECK(c->user);
        REQUIRE(lib.remove(copy, error));
        CHECK(byFile(lib, fs::path(copy)) == nullptr);
        CHECK_FALSE(lib.remove(v8Id, error));
        CHECK(fs::is_regular_file(v8Id));

        // without a program there are no curves, and nothing is asked
        lib.tick(0.1f);
        CHECK(byFile(lib, shipped / "v8.json")->curve.empty());
    }
}

// The folders are looked at every three seconds, on the interface's thread whatever workspace is shown; reading every
// file each time held a frame for some 120 ms (package FP, 23 Dec: a hitch every three seconds).
TEST_CASE("shell: the garage's library reads its files again only when a folder changed", "[shell][files][garage]")
{
    const fs::path user = fs::path(TEE_SOURCE_DIR) / "out" / "shell" / "files" / "garage-looks";
    std::error_code ec;
    fs::remove_all(user, ec);
    REQUIRE(fs::create_directories(user));
    const fs::path shipped = fs::path(TEE_SOURCE_DIR) / "content" / "builds";
    player::SimAdapter::Options o;
    o.directory = fs::path(TEE_SOURCE_SIM_DIR);
    std::string errors;
    const std::unique_ptr<player::SimAdapter> sim = test::sharedAdapter(errors, o);
    INFO(errors);
    REQUIRE(sim != nullptr);
    files::BuildFile doc(sim->build());
    app::GarageLibrary lib(doc, std::shared_ptr<Sim>(), shipped, user);
    const auto seconds = [&lib](int s) {
        for (int i = 0; i < 10 * s; ++i)
            lib.tick(0.1f);
    };
    const std::uint64_t reads = lib.reads(), revision = lib.revision();
    const std::size_t count = lib.builds().size();
    seconds(20);
    CHECK(lib.reads() == reads);
    CHECK(lib.revision() == revision);      // (each reading made GARAGE's cards again too)

    // the engine's program made again from the same source (the background compile, a QUALITY change): the same fields,
    // and every file reads the same
    const std::shared_ptr<Sim> again = Sim::compile(fs::path(TEE_SOURCE_SIM_DIR), Sim::Options{}, errors);
    INFO(errors);
    REQUIRE(again != nullptr);
    const Fields& first = sim->build().fields();
    REQUIRE(again->fields().generation() != first.generation());
    sim->build().rebind(again->fields());
    seconds(4);
    CHECK(lib.reads() == reads);
    sim->build().rebind(first);
    seconds(4);
    CHECK(lib.reads() == reads);

    // another program's file comes, changes and goes: each seen within a look
    const fs::path file = user / "from-elsewhere.json";
    fs::copy_file(shipped / "v8.json", file);
    seconds(4);
    CHECK(lib.reads() == reads + 1);
    REQUIRE(lib.builds().size() == count + 1);
    REQUIRE(byFile(lib, file) != nullptr);
    fs::copy_file(shipped / "engines" / "ref-10-inline-6.json", file, fs::copy_options::overwrite_existing);
    seconds(4);
    CHECK(lib.reads() == reads + 2);
    REQUIRE(byFile(lib, file) != nullptr);
    CHECK(byFile(lib, file)->part == Part::engine);
    // the same size, another time
    fs::last_write_time(file, fs::last_write_time(file) + std::chrono::seconds(2));
    seconds(4);
    CHECK(lib.reads() == reads + 3);
    REQUIRE(fs::remove(file));
    seconds(4);
    CHECK(lib.reads() == reads + 4);
    CHECK(lib.builds().size() == count);

    // the current card follows the document's own words with no file read
    std::string error;
    REQUIRE(lib.load(byFile(lib, shipped / "v8.json")->id, Part::whole, error));
    sim->build().name = "one name";
    lib.tick(0.1f);
    CHECK(byFile(lib, shipped / "v8.json")->name == "one name");
    sim->build().name = "another name";     // (unsaved already: neither the hash nor the star moves)
    lib.tick(0.1f);
    CHECK(byFile(lib, shipped / "v8.json")->name == "another name");
    CHECK(lib.reads() == reads + 4);
}

// A file another program holds as it is read (a virus scan, a sync client) opens a moment later with its name, size and time
// as they were: it is tried again, alone (VER-G's finding, 23 Dec).
TEST_CASE("shell: a build file that would not open is in GARAGE one look after it does", "[shell][files][garage]")
{
    const fs::path user = fs::path(TEE_SOURCE_DIR) / "out" / "shell" / "files" / "garage-held";
    std::error_code ec;
    fs::remove_all(user, ec);
    REQUIRE(fs::create_directories(user));
    const fs::path shipped = fs::path(TEE_SOURCE_DIR) / "content" / "builds";
    player::SimAdapter::Options o;
    o.directory = fs::path(TEE_SOURCE_SIM_DIR);
    std::string errors;
    const std::unique_ptr<player::SimAdapter> sim = test::sharedAdapter(errors, o);
    INFO(errors);
    REQUIRE(sim != nullptr);
    files::BuildFile doc(sim->build());
    // (three of the user's own, so that the one held has a place between)
    for (const char* name : { "a.json", "held.json", "z.json" })
        fs::copy_file(shipped / "v8.json", user / name);
    {
        std::ofstream broken(user / "broken.json");
        broken << "no build";
    }
    app::GarageLibrary lib(doc, std::shared_ptr<Sim>(), shipped, user);
    const auto ids = [&lib] {
        std::vector<std::string> out;
        for (const auto& b : lib.builds())
            out.push_back(b.id);
        return out;
    };
    const auto seconds = [&lib](int s) {
        for (int i = 0; i < 10 * s; ++i)
            lib.tick(0.1f);
    };
    const std::vector<std::string> all = ids();
    REQUIRE(byFile(lib, user / "held.json") != nullptr);

    bool held = true;
    std::vector<std::string> asked;
    lib.readText = [&](const fs::path& f, std::string& text) {
        asked.push_back(f.filename().string());
        return !(held && f.filename() == "held.json") && files::readText(f, text);
    };
    // its time moves (a card already shown), and it is held as it is read
    fs::last_write_time(user / "held.json", fs::last_write_time(user / "held.json") + std::chrono::seconds(2));
    seconds(4);
    CHECK(byFile(lib, user / "held.json") == nullptr);
    const std::uint64_t reads = lib.reads(), revision = lib.revision();
    asked.clear();
    seconds(7);         // two looks or three: that file alone asked for, not the broken one, and no card made again
    CHECK(asked.size() >= 2);
    CHECK(std::all_of(asked.begin(), asked.end(), [](const std::string& f) { return f == "held.json"; }));
    CHECK(lib.revision() == revision);
    held = false;
    seconds(4);
    REQUIRE(byFile(lib, user / "held.json") != nullptr);
    CHECK_FALSE(byFile(lib, user / "held.json")->values.empty());
    CHECK(ids() == all);                    // in its own place
    CHECK(lib.reads() == reads);            // the others not read again
    asked.clear();
    seconds(7);
    CHECK(asked.empty());
    // and what the library reads by says of a file it cannot open that it could not
    std::string text;
    CHECK_FALSE(files::readText(user / "not-there.json", text));
}

// The test suite's fixtures under content/builds (kFixtureFolders: combo/, the combination archetypes and the fuzzer's
// findings, builds that diverge) are not the application's: GARAGE never lists one, and lists every shipped build it
// listed before (the same count as the whole tree less the fixtures' own).
TEST_CASE("shell: the garage's library lists no test fixture", "[shell][files][garage]")
{
    const fs::path shipped = fs::path(TEE_SOURCE_DIR) / "content" / "builds";
    const fs::path combo = shipped / "combo";
    const fs::path none = fs::path(TEE_SOURCE_DIR) / "out" / "shell" / "files" / "garage-none";
    player::SimAdapter::Options o;
    o.directory = fs::path(TEE_SOURCE_SIM_DIR);
    std::string errors;
    const std::unique_ptr<player::SimAdapter> sim = test::sharedAdapter(errors, o);
    INFO(errors);
    REQUIRE(sim != nullptr);
    files::BuildFile doc(sim->build());
    const app::GarageLibrary lib(doc, std::shared_ptr<Sim>(), shipped, none);
    // the fixtures as the shipped directory itself: what the library read under combo/ before it was ruled out
    const app::GarageLibrary fixtures(doc, std::shared_ptr<Sim>(), combo, none);
    REQUIRE(fixtures.builds().size() >= 5);
    std::size_t archetypes = 0;
    for (const auto& b : lib.builds())
    {
        const std::string rel = fs::path(b.id).lexically_relative(shipped).generic_string();
        INFO(rel);
        CHECK(rel.rfind("combo/", 0) != 0);
        CHECK(b.name.find("(combo)") == std::string::npos);
        if (rel.rfind("archetypes/", 0) == 0)
            ++archetypes;
    }
    // every archetype still there: as many as archetypes/ has readable builds
    std::size_t archetypeFiles = 0;
    for (const auto& e : fs::directory_iterator(shipped / "archetypes"))
        if (e.path().extension() == ".json")
            ++archetypeFiles;
    CHECK(archetypes == archetypeFiles);
    // and nothing else lost: the whole tree as it was read before is these plus the fixtures
    std::size_t before = 0;
    for (auto it = fs::recursive_directory_iterator(shipped); it != fs::recursive_directory_iterator(); ++it)
        if (it->is_regular_file() && it->path().extension() == ".json")
            ++before;
    std::size_t fixtureFiles = 0;
    for (auto it = fs::recursive_directory_iterator(combo); it != fs::recursive_directory_iterator(); ++it)
        if (it->is_regular_file() && it->path().extension() == ".json")
            ++fixtureFiles;
    INFO("listed " << lib.builds().size() << ", fixtures listed alone " << fixtures.builds().size() << ", files "
                   << before << ", fixture files " << fixtureFiles);
    CHECK(lib.builds().size() + fixtures.builds().size() <= before);
    CHECK(fixtures.builds().size() <= fixtureFiles);
    CHECK(lib.builds().size() >= before - fixtureFiles - 4);   // a few shipped files may not read as builds
}

TEST_CASE("shell: the garage's library makes each whole build's curve in the background", "[shell][files][garage][nightly]")
{
    const fs::path user = fs::path(TEE_SOURCE_DIR) / "out" / "shell" / "files" / "garage-user-curves";
    std::error_code ec;
    fs::remove_all(user, ec);
    const fs::path shipped = fs::path(TEE_SOURCE_DIR) / "content" / "builds";
    std::string errors;
    player::SimAdapter::Options o;
    const std::unique_ptr<player::SimAdapter> sim = test::sharedAdapter(errors, o);
    INFO(errors);
    REQUIRE(sim != nullptr);
    files::BuildFile doc(sim->build());
    // The cards are made only while GARAGE wants them (GarageLibrary::wanted, which GarageWorkspace::step says each frame
    // GARAGE is shown; 65f55df5). Never wanted, a library asks for none, however long it ticks.
    {
        app::GarageLibrary lib(doc, sim->host().sim(), shipped, user);
        for (int i = 0; i < 50; ++i)
        {
            lib.tick(0.02f);
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
        }
        CHECK(lib.curvesAsked() == 0);
        CHECK_FALSE(lib.makingCurves());
        for (const auto& b : lib.builds())
            CHECK(b.curve.empty());
    }
    // Wanted each tick, as GARAGE shown says it each frame: each whole build's curve is made in the background, one at a
    // time (or the dyno says why not). No card in view (an empty list): the library's own order, the case's meaning.
    {
        app::GarageLibrary lib(doc, sim->host().sim(), shipped, user);
        CHECK(byFile(lib, shipped / "default.json")->curve.empty());           // nothing blocks: empty until made
        const auto made = [&] {
            for (const auto& b : lib.builds())
                if (!b.curve.empty())
                    return true;
            return false;
        };
        for (int i = 0; i < 3000 && lib.curveError().empty() && !made(); ++i)
        {
            lib.wanted({});
            lib.tick(0.02f);
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
        }
        INFO("error: " << lib.curveError() << " making: " << lib.makingCurves());
        CHECK((!lib.curveError().empty() || made()));
        for (const auto& b : lib.builds())
            if (!b.curve.empty())
            {
                CHECK(b.part == Part::whole);
                CHECK(b.curve.peakTorque().value > 10.0);       // N m
                CHECK(b.curve.peakPower().value > 1000.0);      // W
            }
    }
}

// The shell's BuildLibrary owns which files are builds a person opens (the lead's ruling; card A's assistant reads it):
// its wholeBuilds() are GARAGE's whole builds, one for one, each loading by its folder-qualified name; no fixture
// (combo/) and no part is listed or loads, each refused in words. On the real content tree; the program's front end
// only (its Fields: no compile).
TEST_CASE("shell: the library's whole builds are GARAGE's, by folder-qualified name; no fixture, no part",
          "[shell][files][garage]")
{
    const fs::path shipped = fs::path(TEE_SOURCE_DIR) / "content" / "builds";
    const fs::path user = fs::path(TEE_SOURCE_DIR) / "out" / "shell" / "files" / "whole-builds-user";
    std::error_code ec;
    fs::remove_all(user, ec);
    std::string errors;
    const std::unique_ptr<Program> program = Program::fromDirectory(fs::path(TEE_SOURCE_SIM_DIR), "engine.fm", {}, errors);
    INFO(errors);
    REQUIRE(program != nullptr);
    std::string error;
    const std::unique_ptr<Schema> schema = Schema::of(program->fminus(), "Engine", error);
    REQUIRE(schema != nullptr);
    const std::unique_ptr<Fields> fields = Fields::of(*schema, error);
    REQUIRE(fields != nullptr);
    tee::Build build(*fields);
    files::BuildFile doc(build);

    const app::GarageLibrary garage(doc, std::shared_ptr<Sim>(), shipped, user);
    const files::BuildLibrary library(shipped, user);
    const std::vector<files::WholeBuild> whole = library.wholeBuilds(*fields);

    // GARAGE's whole builds, one for one
    std::size_t garageWhole = 0, archetypes = 0;
    std::string aPart;
    for (const auto& b : garage.builds())
    {
        const fs::path rel = fs::path(b.id).lexically_relative(shipped);
        fs::path stem = rel;
        stem.replace_extension();
        if (b.part != Part::whole)
        {
            if (aPart.empty() && rel.has_parent_path())
                aPart = stem.generic_string();
            continue;
        }
        ++garageWhole;
        INFO(rel.generic_string());
        const bool listed = std::any_of(whole.begin(), whole.end(), [&](const files::WholeBuild& w) {
            return fs::equivalent(w.file, fs::path(b.id), ec);
        });
        CHECK(listed);
        if (stem.generic_string().rfind("archetypes/", 0) == 0)
            ++archetypes;
    }
    CHECK(whole.size() == garageWhole);
    CHECK(archetypes >= 20);

    // each loads by its name, and nothing listed is a fixture
    for (const files::WholeBuild& w : whole)
    {
        INFO(w.name);
        CHECK(w.name.rfind("combo/", 0) != 0);
        files::BuildSummary s;
        CHECK(library.summary(w.name, s));
        CHECK(s.name == w.name);
        std::vector<std::string> warnings;
        CHECK(library.load(doc, w.name, warnings, error));
        CHECK(fs::equivalent(doc.file(), w.file, ec));
    }

    // a fixture is refused, in words, by its qualified name
    std::string fixture;
    for (auto it = fs::recursive_directory_iterator(shipped / "combo"); it != fs::recursive_directory_iterator(); ++it)
        if (it->is_regular_file() && it->path().extension() == ".json")
        {
            fs::path stem = it->path().lexically_relative(shipped);
            stem.replace_extension();
            fixture = stem.generic_string();
            break;
        }
    REQUIRE_FALSE(fixture.empty());
    std::vector<std::string> warnings;
    CHECK_FALSE(library.load(doc, fixture, warnings, error));
    CHECK(error.find("fixture") != std::string::npos);
    files::BuildSummary s;
    CHECK_FALSE(library.summary(fixture, s));

    // a part (GARAGE's: what its fields hold) is not listed and is refused, in words
    REQUIRE_FALSE(aPart.empty());
    INFO(aPart);
    CHECK(std::none_of(whole.begin(), whole.end(), [&](const files::WholeBuild& w) { return w.name == aPart; }));
    CHECK_FALSE(library.load(doc, aPart, warnings, error));
    CHECK(error.find("part") != std::string::npos);

    // names that are none
    CHECK_FALSE(library.load(doc, "archetypes/../default", warnings, error));
    CHECK_FALSE(library.load(doc, "archetypes/no such build", warnings, error));
}

// GARAGE made over an owner's folder holding a file whose name is not text (the lead, 21 Dec): made, nothing thrown,
// that file not offered (a card is opened by its id, and that name is none: said once on the console), the other
// builds offered. Before 21 Dec the app ended at start here on Windows (its summary took `e.file.string()`). The name:
// a lone surrogate on Windows (made through a wide path: NTFS allows it), bytes that are not UTF-8 elsewhere; macOS's
// APFS refuses such a name, and the case then warns and stops.
TEST_CASE("shell: GARAGE made over a file whose name is not text: made, that file not offered, the rest offered",
          "[shell][files][garage]")
{
    const fs::path shipped = fs::path(TEE_SOURCE_DIR) / "content" / "builds";
    const fs::path user = fs::path(TEE_SOURCE_DIR) / "out" / "shell" / "files" / "garage-not-text";
    std::error_code ec;
    fs::remove_all(user, ec);
    fs::create_directories(user, ec);
    fs::copy_file(shipped / "v8.json", user / "mine.json", ec);
    REQUIRE_FALSE(ec);
#ifdef _WIN32
    const fs::path odd = user / fs::path(std::wstring(L"odd\xD800.json"));
#else
    const fs::path odd = user / fs::path(std::string("odd\xE9.json"));
#endif
    fs::copy_file(shipped / "v8.json", odd, ec);
    if (ec || !fs::exists(odd, ec))
    {
        WARN("this file system refuses a name that is not text: nothing to show here");
        return;
    }
    player::SimAdapter::Options o;
    o.directory = fs::path(TEE_SOURCE_SIM_DIR);
    std::string errors;
    const std::unique_ptr<player::SimAdapter> sim = test::sharedAdapter(errors, o);
    INFO(errors);
    REQUIRE(sim != nullptr);
    files::BuildFile doc(sim->build());
    const app::GarageLibrary lib(doc, std::shared_ptr<Sim>(), shipped, user);   // the app's summary, made: no throw
    bool mine = false;
    std::size_t shippedCards = 0, userCards = 0;
    for (const auto& b : lib.builds())
    {
        CHECK(files::isUtf8(b.id));
        CHECK(files::isUtf8(b.name));
        CHECK(b.id.find("odd") == std::string::npos);
        mine = mine || b.id.find("mine.json") != std::string::npos;
        shippedCards += b.user ? 0 : 1;
        userCards += b.user ? 1 : 0;
    }
    CHECK(mine);
    CHECK(userCards == 1);   // "mine" alone of the owner's: the other file not offered
    CHECK(shippedCards > 10);
}

// The card asked for last is kept by its id (files::utf8). Before, it was kept by path::string(), which throws on this
// name where the code page is not UTF-8, with nothing to catch it: the application ended when the card's curve was asked
// for (a Windows runner's to show: this program carries no manifest). Asked for only: no curve is waited for.
TEST_CASE("shell: GARAGE asks for the curve of a build named outside the code page, and keeps its id",
          "[shell][files][garage]")
{
    const fs::path user = fs::path(TEE_SOURCE_DIR) / "out" / "shell" / "files" / "garage-asked-name";
    std::error_code ec;
    fs::remove_all(user, ec);
    fs::create_directories(user, ec);
    const fs::path greek = user / fs::path(u8"\u0394\u03AD\u03BB\u03C4\u03B1.json");
    fs::copy_file(fs::path(TEE_SOURCE_DIR) / "content" / "builds" / "v8.json", greek, ec);
    REQUIRE_FALSE(ec);
    std::string errors;
    const std::unique_ptr<player::SimAdapter> sim = test::sharedAdapter(errors);
    INFO(errors);
    REQUIRE(sim != nullptr);
    files::BuildFile doc(sim->build());
    app::GarageLibrary lib(doc, sim->host().sim(), fs::path(), user);
    const std::string id = files::utf8(greek);
    lib.prefer(id);
    for (int i = 0; i < 100 && lib.curvesAsked() == 0; ++i)
    {
        lib.wanted({});
        lib.tick(0.02f);
    }
    INFO("error: " << lib.curveError());
    CHECK(lib.curvesAsked() == 1);
    CHECK(lib.lastAsked() == id);
}

// A file saved over after its card was read, by something that does not tell this library (the frame's save, an editor):
// its curve was made of the file as it had become and kept under the values the card still had, so another file that
// still holds those values showed it (docs/handoffs/fp-stamps.md, row 8). Asked for only: no curve is waited for.
TEST_CASE("shell: GARAGE asks for no curve of a file written since its card was read, until it has read it again",
          "[shell][files][garage]")
{
    const fs::path archetypes = fs::path(TEE_SOURCE_DIR) / "content" / "builds" / "archetypes";
    const fs::path user = fs::path(TEE_SOURCE_DIR) / "out" / "shell" / "files" / "garage-written-since";
    std::error_code ec;
    fs::remove_all(user, ec);
    fs::create_directories(user, ec);
    const fs::path file = user / "a.json", copy = user / "copy.json";
    fs::copy_file(archetypes / "small-block-57-carb.json", file);
    fs::copy_file(archetypes / "small-block-57-carb.json", copy);
    std::string errors;
    const std::unique_ptr<player::SimAdapter> sim = test::sharedAdapter(errors);
    INFO(errors);
    REQUIRE(sim != nullptr);
    files::BuildFile doc(sim->build());
    app::GarageLibrary lib(doc, sim->host().sim(), fs::path(), user);
    REQUIRE(lib.builds().size() == 2);
    const std::string id = files::utf8(file);
    fs::copy_file(archetypes / "vr6-28.json", file, fs::copy_options::overwrite_existing);

    // chosen, so asked for first: passed over, and the one whose file is as it was read is asked for
    lib.prefer(id);
    for (int i = 0; i < 10; ++i)
    {
        lib.wanted({ id });
        lib.tick(0.001f);
    }
    CHECK(lib.curvesAsked() == 1);
    CHECK(lib.lastAsked() == files::utf8(copy));

    // the folder looked at again: the card has the new values, and is asked for
    lib.tick(60.0f);
    REQUIRE(valueOf(*byFile(lib, file), "engine.cylinders") == 6.0);
    lib.prefer(id);
    for (int i = 0; i < 10 && lib.lastAsked() != id; ++i)
    {
        lib.wanted({ id });
        lib.tick(0.001f);
    }
    CHECK(lib.lastAsked() == id);
    CHECK(lib.curvesAsked() == 2);
}
