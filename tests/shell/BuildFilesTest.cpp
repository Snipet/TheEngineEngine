// tests/shell/BuildFilesTest.cpp: builds on disk (shell/files/BuildFiles.h): the dirty flag, open and save, a part
// apart from the rest, the recent files, and the library the GARAGE workspace lists (shipped and the user's: list,
// summary, load, save, duplicate, delete). On the simulator's own document (sim/engine.fm), in a folder of the test's.
#include "files/BuildFiles.h"
#include "player/SimAdapter.h"
#include "support/SharedSim.h"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <memory>
#include <string>
#include <vector>

using namespace tee;
namespace fs = std::filesystem;

namespace
{
    fs::path freshFolder(const char* name)
    {
        const fs::path dir = fs::path(TEE_SOURCE_DIR) / "out" / "shell" / "files" / name;
        std::error_code ec;
        fs::remove_all(dir, ec);
        fs::create_directories(dir, ec);
        return dir;
    }

    std::unique_ptr<player::SimAdapter> simulator()
    {
        player::SimAdapter::Options o;
        o.directory = fs::path(TEE_SOURCE_SIM_DIR);
        std::string errors;
        std::unique_ptr<player::SimAdapter> sim = test::sharedAdapter(errors, o);
        INFO(errors);
        REQUIRE(sim != nullptr);
        return sim;
    }
}

TEST_CASE("shell: a build saved, changed and opened again; the dirty flag; a part apart",
          "[shell][files][sharedsim]")
{
    const fs::path dir = freshFolder("document");
    const auto sim = simulator();
    tee::Build& build = sim->build();
    files::BuildFile doc(build);

    CHECK_FALSE(doc.dirty());
    CHECK(doc.file().empty());
    CHECK(doc.title() == "Untitled");
    std::string error;
    CHECK_FALSE(doc.save(error));               // untitled: the caller asks for a file
    CHECK_FALSE(error.empty());

    const double was = build.get("engine.compression");
    REQUIRE(build.set("engine.compression", was + 1.0));
    CHECK(doc.dirty());
    CHECK(doc.title() == "Untitled *");

    build.name = "Mine";
    REQUIRE(doc.saveAs(dir / "mine", BuildPart::Whole, error));      // ".json" added
    INFO(error);
    CHECK(doc.file() == dir / "mine.json");
    CHECK(fs::is_regular_file(dir / "mine.json"));
    CHECK_FALSE(doc.dirty());
    CHECK(doc.title() == "Mine");

    // an undo makes it dirty, a redo clean again (the flag is the values', not a count of edits)
    REQUIRE(build.undo());
    CHECK(doc.dirty());
    REQUIRE(build.redo());
    CHECK_FALSE(doc.dirty());

    // the notes count too
    build.notes = "a note";
    CHECK(doc.dirty());
    REQUIRE(doc.save(error));
    CHECK_FALSE(doc.dirty());

    // a new build: defaults, no file, clean
    doc.makeNew();
    CHECK(doc.file().empty());
    CHECK_FALSE(doc.dirty());
    CHECK(build.get("engine.compression") == was);

    // opened again: the value is back, the file is it, clean, and it is the newest recent file
    std::vector<std::string> warnings;
    REQUIRE(doc.open(dir / "mine.json", BuildPart::Whole, warnings, error));
    CHECK(build.get("engine.compression") == was + 1.0);
    CHECK(build.name == "Mine");
    CHECK(build.notes == "a note");
    CHECK_FALSE(doc.dirty());
    REQUIRE_FALSE(doc.recent().list().empty());
    CHECK(doc.recent().list().front() == dir / "mine.json");

    // the car alone: written apart; loading it touches only the car, and makes the build dirty, not the file another
    const double mass = build.get("car.mass");
    REQUIRE(doc.saveAs(dir / "car-part.json", BuildPart::Car, error));
    CHECK(doc.file() == dir / "mine.json");
    REQUIRE(build.set("car.mass", mass + 100.0));
    REQUIRE(build.set("engine.compression", was));
    REQUIRE(doc.open(dir / "car-part.json", BuildPart::Car, warnings, error));
    CHECK(build.get("car.mass") == mass);
    CHECK(build.get("engine.compression") == was);          // not the car's: left as it was
    CHECK(doc.file() == dir / "mine.json");
    CHECK(doc.dirty());
    // a part's file is refused as another part, and as a whole build
    CHECK_FALSE(doc.open(dir / "car-part.json", BuildPart::Engine, warnings, error));
    CHECK_FALSE(error.empty());
    // a file that is no build
    {
        std::ofstream(dir / "junk.json") << "{ not json";
    }
    CHECK_FALSE(doc.open(dir / "junk.json", BuildPart::Whole, warnings, error));
}

// Each field's source is the file's, outside the hash (C's Build::sourcesText, docs/handoffs/c-build-sources.md): a
// tool's entry written on a value already so makes the build unsaved, its undo clean again, a save clean.
TEST_CASE("shell: a field's source alone makes the build unsaved; its undo and a save make it clean",
          "[shell][files][sharedsim]")
{
    const fs::path dir = freshFolder("sources");
    const auto sim = simulator();
    tee::Build& build = sim->build();
    files::BuildFile doc(build);
    std::string error;
    REQUIRE(doc.saveAs(dir / "cited", BuildPart::Whole, error));
    CHECK_FALSE(doc.dirty());
    const std::uint64_t hash = build.hash();
    REQUIRE(build.setSource("engine.compression", {"the maker's sheet", "published"}));
    CHECK(build.hash() == hash);   // a note: no value moved
    CHECK(doc.dirty());
    REQUIRE(build.undo());
    CHECK_FALSE(doc.dirty());
    REQUIRE(build.redo());
    REQUIRE(doc.save(error));
    CHECK_FALSE(doc.dirty());
    REQUIRE(build.undo());   // the entry undone after the save: the file has it, the build not
    CHECK(doc.dirty());
}

// The bake's own write (BuildFile::absorbBake, from ServiceBake's hook in the app) keeps a build clean only when nothing was
// unsaved just before it: the hash, the name, the notes and the fields' sources as marked. Each of the four unsaved
// before a write: the build stays unsaved after it, and still after that change is taken back (the write happened
// while unsaved: its tables ride with the next save). Without a part of the condition, taking that change back would
// read clean. The write here is a value set as the bake sets its tables; the app's cases run the real bake
// (tests/shell/app/GarageLoadTest.cpp).
TEST_CASE("shell: the bake's write keeps a build clean only when nothing was unsaved before it",
          "[shell][files][sharedsim]")
{
    const fs::path dir = freshFolder("absorb");
    const auto sim = simulator();
    tee::Build& build = sim->build();
    files::BuildFile doc(build);
    std::string error;
    REQUIRE(doc.saveAs(dir / "baked", BuildPart::Whole, error));
    REQUIRE_FALSE(doc.dirty());

    const double bore = build.get("engine.bore");
    double step = 0.0;
    const auto bakeWrites = [&] {   // a value the owner did not touch, moved as by the bake: each time a new hash
        const std::uint64_t before = build.hash();
        step += 0.0005;
        build.beginGesture();
        REQUIRE(build.set("engine.bore", bore + step));
        build.endGesture();
        REQUIRE(build.hash() != before);
        doc.absorbBake(before, build.hash());
    };

    SECTION("clean before the write: clean after it")
    {
        bakeWrites();
        CHECK_FALSE(doc.dirty());
    }
    SECTION("the name unsaved: unsaved, and still once the name is back")
    {
        const std::string name = build.name;
        build.name = name + " (renamed)";
        REQUIRE(doc.dirty());
        bakeWrites();
        CHECK(doc.dirty());
        build.name = name;
        CHECK(doc.dirty());
    }
    SECTION("the notes unsaved: unsaved, and still once the notes are back")
    {
        const std::string notes = build.notes;
        build.notes = notes + " a line of the owner's";
        REQUIRE(doc.dirty());
        bakeWrites();
        CHECK(doc.dirty());
        build.notes = notes;
        CHECK(doc.dirty());
    }
    SECTION("a field's source unsaved: unsaved, and still once the source is gone")
    {
        REQUIRE(build.setSource("engine.compression", {"the maker's sheet", "published"}));
        REQUIRE(doc.dirty());
        bakeWrites();
        CHECK(doc.dirty());
        REQUIRE(build.removeSource("engine.compression"));
        CHECK(doc.dirty());
    }
    SECTION("the hash unsaved (the owner's own value): unsaved after the write")
    {
        build.beginGesture();
        REQUIRE(build.set("engine.compression", build.get("engine.compression") + 0.5));
        build.endGesture();
        REQUIRE(doc.dirty());
        bakeWrites();
        CHECK(doc.dirty());
    }
}

// What a question was asked about moves on with the bake's writes only from what it was: an edit made since is not carried
// along by the bake that answers it (VER-E, 24 Dec: no case held it, and the edit would have gone with the yes).
TEST_CASE("shell: a build asked about is still that build after a bake's write, not after an edit and then the bake's",
          "[shell][files][sharedsim]")
{
    const auto sim = simulator();
    tee::Build& build = sim->build();
    files::BuildFile doc(build);
    double key = 100.0;
    const auto bakes = [&] {
        const std::uint64_t before = build.hash();
        REQUIRE(build.setValuesOutside(build.fieldOf("ecu.maps.knockLimitKey"), { key += 1.0 }));
        doc.absorbBake(before, build.hash());
    };
    const auto asked = doc.see();
    bakes();
    bakes();
    CHECK(doc.still(*asked));
    REQUIRE(build.set("engine.compression", build.get("engine.compression") + 0.5));
    CHECK_FALSE(doc.still(*asked));
    bakes();
    CHECK_FALSE(doc.still(*asked));
    const auto again = doc.see();        // asked anew, of the build as it now is
    bakes();
    CHECK(doc.still(*again));
    CHECK_FALSE(doc.still(*asked));
}

// A document's file goes with it across undo (the lead, 24 Dec), and a file holds one document: written by another, it is
// no longer the first's. The same file opened again is the same document's at another time.
TEST_CASE("shell: undo across an open: each build its own file, and a file written over is no more its first's",
          "[shell][files][sharedsim]")
{
    const fs::path dir = freshFolder("documents");
    const auto sim = simulator();
    tee::Build& build = sim->build();
    files::BuildFile doc(build);
    std::vector<std::string> warnings;
    std::string error;
    const auto heavier = [&build](double by) { return build.set("spec.car.mass", build.get("spec.car.mass") + by); };
    REQUIRE(heavier(5.0));
    REQUIRE(doc.saveAs(dir / "a.json", BuildPart::Whole, error));
    REQUIRE(heavier(5.0));
    REQUIRE(doc.saveAs(dir / "b.json", BuildPart::Whole, error));    // the same document, renamed on the disk
    CHECK(doc.file() == dir / "b.json");

    // opened over, and saved into the first's file: the first has none any more, and says it is unsaved
    REQUIRE(doc.open(dir / "a.json", BuildPart::Whole, warnings, error));
    REQUIRE(heavier(100.0));
    REQUIRE(doc.saveAs(dir / "b.json", BuildPart::Whole, error));
    REQUIRE(build.undo());
    CHECK(doc.file() == dir / "b.json");
    CHECK(doc.dirty());
    REQUIRE(build.undo());
    CHECK(doc.file().empty());
    CHECK(doc.dirty());
    CHECK_FALSE(doc.save(error));
    REQUIRE(build.redo());
    REQUIRE(build.redo());
    CHECK(doc.file() == dir / "b.json");
    CHECK_FALSE(doc.dirty());

    // the same file opened again and saved: undone, the build is that file's still, and not what it holds
    REQUIRE(heavier(3.0));
    REQUIRE(doc.open(dir / "b.json", BuildPart::Whole, warnings, error));
    REQUIRE(heavier(9.0));
    REQUIRE(doc.save(error));
    REQUIRE(build.undo());
    REQUIRE(build.undo());
    CHECK(doc.file() == dir / "b.json");
    CHECK(doc.dirty());
    REQUIRE(build.undo());               // as b.json was before that save: it holds another now
    CHECK(doc.file() == dir / "b.json");
    CHECK(doc.dirty());

    // the same with another build opened between the two (VER-S): still that file's document
    REQUIRE(doc.save(error));
    const std::uint64_t first = build.hash();
    REQUIRE(doc.open(fs::path(TEE_SOURCE_DIR) / "content" / "builds" / "v8.json", BuildPart::Whole, warnings, error));
    REQUIRE(doc.open(dir / "b.json", BuildPart::Whole, warnings, error));
    REQUIRE(heavier(21.0));
    REQUIRE(doc.save(error));
    REQUIRE(build.undo());
    REQUIRE(build.undo());
    CHECK(doc.file().filename() == "v8.json");
    CHECK_FALSE(doc.dirty());
    REQUIRE(build.undo());
    CHECK(build.hash() == first);
    CHECK(doc.file() == dir / "b.json");
    CHECK(doc.dirty());
}

namespace
{
    std::string textOf(const fs::path& file)
    {
        std::ifstream in(file, std::ios::binary);
        return { std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>() };
    }

    // The build as it is, saved, with its trim of the idle (its range: -400 to 800) 1500 in the file
    void writeCut(tee::Build& build, const fs::path& file)
    {
        REQUIRE(build.set("engine.idleTrim", 123.0));
        std::string text = build.save(), error;
        const std::string had = "\"idleTrim\": 123";
        const std::size_t at = text.find(had);
        REQUIRE(at != std::string::npos);
        std::size_t end = at + had.size();
        while (end < text.size() && (text[end] == '.' || text[end] == '0'))
            ++end;
        text.replace(at, end - at, "\"idleTrim\": 1500");
        std::ofstream(file, std::ios::binary) << text;
    }
}

// What Save would lose (docs/handoffs/fp-load-warnings.md): the caller asks while cutIn says something, and saves on a yes.
TEST_CASE("shell: a file whose value was cut on opening: asked of until it is written, never of another name, not of an "
          "edited value", "[shell][files][sharedsim]")
{
    const fs::path dir = freshFolder("cut");
    const auto sim = simulator();
    tee::Build& build = sim->build();
    files::BuildFile doc(build);
    writeCut(build, dir / "Over.json");
    std::vector<std::string> warnings;
    std::string error;
    const auto open = [&] { REQUIRE(doc.open(dir / "Over.json", BuildPart::Whole, warnings, error)); };
    open();
    CHECK(build.get("engine.idleTrim") == 800.0);
    CHECK_FALSE(doc.dirty());   // (the lead's ruling: read as saved)
    REQUIRE(doc.cutIn(doc.file()).size() == 1);
    CHECK(doc.cutIn(doc.file())[0].had == 1500.0);
    CHECK(doc.cutIn(dir / "Over").size() == 1);          // the same file, by the name a chooser may give it
    CHECK(doc.cutIn(dir / "Other.json").empty());

    // edited since: the person's own; and undone, the question again
    REQUIRE(build.set("engine.idleTrim", 700.0));
    CHECK(doc.cutIn(doc.file()).empty());
    REQUIRE(build.undo());
    CHECK(doc.cutIn(doc.file()).size() == 1);

    // the same file opened again there makes no step, and the edit redone after it is still the person's own (VER-S)
    open();
    CHECK(doc.cutIn(doc.file()).size() == 1);
    REQUIRE(build.redo());
    REQUIRE(build.get("engine.idleTrim") == 700.0);
    CHECK(doc.cutIn(doc.file()).empty());
    REQUIRE(build.undo());
    CHECK(doc.cutIn(doc.file()).size() == 1);

    // saved as another: the first keeps its value, and neither is asked of
    REQUIRE(doc.saveAs(dir / "Other.json", BuildPart::Whole, error));
    CHECK(textOf(dir / "Over.json").find("\"idleTrim\": 1500") != std::string::npos);
    CHECK(doc.cutIn(doc.file()).empty());

    // written over: not asked again, nor by an undo and a redo of the open, nor of an earlier reading of the same file
    open();
    REQUIRE(doc.cutIn(doc.file()).size() == 1);
    REQUIRE(build.set("engine.compression", build.get("engine.compression") + 0.25));
    open();
    REQUIRE(doc.cutIn(doc.file()).size() == 1);
    REQUIRE(doc.save(error));
    CHECK(textOf(dir / "Over.json").find("\"idleTrim\": 1500") == std::string::npos);
    CHECK(doc.cutIn(doc.file()).empty());
    REQUIRE(build.undo());
    CHECK(doc.cutIn(dir / "Over.json").empty());
    REQUIRE(build.redo());
    CHECK(doc.cutIn(dir / "Over.json").empty());

    // a save whose name comes later (the chooser's): of the build it was asked for
    writeCut(build, dir / "Over.json");
    open();
    const files::BuildFile::Taken taken = doc.take();
    CHECK(doc.cutIn(taken, dir / "Over.json").size() == 1);
    CHECK(doc.cutIn(taken, dir / "Else.json").empty());
    doc.makeNew();
    CHECK(doc.cutIn(dir / "Over.json").empty());
    CHECK(doc.cutIn(taken, dir / "Over.json").size() == 1);

    // written while the chooser was open: what was cut then is not in the file any more (VER-S)
    open();
    const files::BuildFile::Taken late = doc.take();
    REQUIRE(doc.cutIn(late, dir / "Over.json").size() == 1);
    REQUIRE(doc.save(error));
    CHECK(doc.cutIn(late, dir / "Over.json").empty());

    // a part loaded into an open build: what was cut is the part's file's, not the build's own (VER-S)
    REQUIRE(doc.saveAs(dir / "Fine.json", BuildPart::Whole, error));
    writeCut(build, dir / "Over.json");
    REQUIRE(doc.open(dir / "Fine.json", BuildPart::Whole, warnings, error));
    REQUIRE(doc.open(dir / "Over.json", BuildPart::Engine, warnings, error));
    REQUIRE(build.get("engine.idleTrim") == 800.0);
    REQUIRE_FALSE(build.loadNotes().empty());
    CHECK(doc.file() == dir / "Fine.json");
    CHECK(doc.cutIn(doc.file()).empty());

    // a whole build loaded by other hands: its lines are not of the file this document has (VER-S)
    REQUIRE(doc.open(dir / "Fine.json", BuildPart::Whole, warnings, error));
    REQUIRE(build.loadFile(dir / "Over.json", BuildPart::Whole, warnings, error));
    REQUIRE(build.get("engine.idleTrim") == 800.0);
    CHECK(doc.cutIn(doc.file()).empty());
}

TEST_CASE("shell: the recent files: newest first, once each, at most ten, kept as text", "[shell][files]")
{
    const fs::path dir = freshFolder("recent");
    files::RecentFiles r;
    for (int i = 0; i < 12; ++i)
    {
        const fs::path f = dir / ("b" + std::to_string(i) + ".json");
        std::ofstream(f) << "{}";
        r.add(f);
    }
    REQUIRE(r.list().size() == files::RecentFiles::kMost);
    CHECK(r.list().front() == dir / "b11.json");
    r.add(dir / "b5.json");
    CHECK(r.list().front() == dir / "b5.json");
    CHECK(r.list().size() == files::RecentFiles::kMost);

    files::RecentFiles back;
    back.load(r.save());
    CHECK(back.list() == r.list());

    fs::remove(dir / "b11.json");
    back.prune();
    CHECK(back.list().size() == files::RecentFiles::kMost - 1);
    for (const fs::path& f : back.list())
        CHECK(f != dir / "b11.json");
}

TEST_CASE("shell: the library: shipped and the user's builds, listed, summed up, loaded, saved, duplicated, deleted",
          "[shell][files][library][sharedsim]")
{
    const fs::path user = freshFolder("library-user");
    const fs::path shipped = fs::path(TEE_SOURCE_DIR) / "content" / "builds";
    const files::BuildLibrary lib(shipped, user);
    const auto sim = simulator();
    files::BuildFile doc(sim->build());

    // the shipped builds are listed with what their files say; the parts' folders are not builds
    std::vector<files::BuildSummary> all = lib.list();
    REQUIRE(all.size() >= 3);
    files::BuildSummary v8;
    REQUIRE(lib.summary("v8", v8));
    CHECK_FALSE(v8.user);
    CHECK_FALSE(v8.title.empty());
    CHECK(v8.part.empty());
    files::BuildSummary d;
    REQUIRE(lib.summary("default", d));
    CHECK(d.layout == "V8 crossplane");
    CHECK(d.displacement > 0.005);
    for (const files::BuildSummary& s : all)
        CHECK(s.part.empty());
    CHECK_FALSE(lib.summary("no such build", d));

    // loaded by name: the document is that file, clean
    std::vector<std::string> warnings;
    std::string error;
    REQUIRE(lib.load(doc, "large-diesel", warnings, error));
    CHECK(doc.file().filename() == "large-diesel.json");
    CHECK_FALSE(doc.dirty());

    // saved as the user's: listed as the user's, named in the file
    REQUIRE(doc.build().set("engine.compression", 15.0));
    REQUIRE(lib.save(doc, "My Diesel", error));
    INFO(error);
    CHECK(doc.file() == user / "My Diesel.json");
    CHECK_FALSE(doc.dirty());
    files::BuildSummary mine;
    REQUIRE(lib.summary("My Diesel", mine));
    CHECK(mine.user);
    CHECK(mine.title == "My Diesel");

    // a user's build of a shipped one's name is listed once, as the user's
    REQUIRE(lib.save(doc, "v8", error));
    int v8s = 0;
    for (const files::BuildSummary& s : lib.list())
        if (s.name == "v8")
        {
            ++v8s;
            CHECK(s.user);
        }
    CHECK(v8s == 1);

    // duplicated, not over another; deleted, the user's only
    REQUIRE(lib.duplicate("My Diesel", "Copy", error));
    REQUIRE(lib.summary("Copy", mine));
    CHECK(mine.title == "Copy");
    CHECK_FALSE(lib.duplicate("My Diesel", "Copy", error));
    CHECK_FALSE(lib.remove("default", error));
    CHECK(fs::is_regular_file(shipped / "default.json"));
    REQUIRE(lib.remove("Copy", error));
    CHECK_FALSE(lib.summary("Copy", mine));
    REQUIRE(lib.remove("v8", error));            // the user's v8: the shipped one is listed again
    REQUIRE(lib.summary("v8", v8));
    CHECK_FALSE(v8.user);

    // names a file system refuses
    for (const char* bad : { "", "a/b", "a\\b", "c:d", " lead", "trail.", "q?" })
    {
        std::string why;
        CHECK_FALSE(files::BuildLibrary::validName(bad, why));
        CHECK_FALSE(why.empty());
    }
    std::string why;
    CHECK(files::BuildLibrary::validName("Twin Turbo 2.0 (E85)", why));
}

// A build named outside the ANSI code page (the lead, 18 Dec, on A's diagnosis of the nine red on Windows): a Greek
// letter and a zero-width space (U+200B) in an owner's file names. path::string() is the ANSI code page on Windows and
// throws on a character it cannot map, and fs::path(std::string) reads UTF-8 bytes as that code page; the library named
// files that way, so one such file broke every listing (GARAGE's, list_builds'). Now each crossing is UTF-8
// (files::utf8, files::pathOf), and the host's Build::saveFile and loadFile (its temporary file was named
// `file.string() + ".writing"`: a save to such a name threw). The case saves to a name with U+200B and to one with a
// Greek letter, so it reaches that half too. ONLY THE WINDOWS RUNNER PROVES THIS: on Linux and macOS a path's narrow
// string is UTF-8 already, so the case passes there before and after; on Windows it threw at the first listing before.
TEST_CASE("shell: builds named outside the ANSI code page: listed, loaded, saved and listed again",
          "[shell][files][library][sharedsim]")
{
    const fs::path user = freshFolder("utf8-names");
    const fs::path shipped = fs::path(TEE_SOURCE_DIR) / "content" / "builds";
    const files::BuildLibrary lib(shipped, user);
    const auto sim = simulator();
    files::BuildFile doc(sim->build());
    // a file's name as the file system has it, UTF-8 by C++20's u8string (not by the code under test)
    const auto u8name = [](const fs::path& p) {
        const std::u8string u = p.filename().u8string();
        return std::string(u.begin(), u.end());
    };
    const auto names = [&user] {
        std::vector<std::string> out;
        std::error_code ec;
        for (const fs::directory_entry& e : fs::directory_iterator(user, ec))
        {
            const std::u8string u = e.path().filename().u8string();
            out.emplace_back(u.begin(), u.end());
        }
        return out;
    };
    const auto has = [](const std::vector<std::string>& v, const std::string& s) {
        return std::find(v.begin(), v.end(), s) != v.end();
    };
    const auto listed = [&lib, &doc, &has](const std::string& name) {
        std::vector<std::string> whole, all;
        for (const files::WholeBuild& b : lib.wholeBuilds(doc.build().fields()))
            whole.push_back(b.name);
        for (const files::BuildSummary& s : lib.list())
            all.push_back(s.name);
        return has(whole, name) && has(all, name);
    };

    // a plain build of the owner's, and two copies a file manager named (the bytes are the file system's own)
    std::string error;
    REQUIRE(lib.save(doc, "plain", error));
    const std::string greek = "\xCE\x94\xCE\xAD\xCE\xBB\xCF\x84\xCE\xB1 V8";   // "Δέλτα V8"
    const std::string zero = "zero\xE2\x80\x8Bwidth";                           // U+200B inside
    for (const std::string& n : { greek, zero })
    {
        std::error_code ec;
        fs::copy_file(user / "plain.json", user / fs::path(std::u8string(n.begin(), n.end()) + u8".json"), ec);
        INFO(ec.message());
        REQUIRE_FALSE(ec);
    }
    REQUIRE(has(names(), greek + ".json"));
    REQUIRE(has(names(), zero + ".json"));

    // listed by their own names, in the whole builds (list_builds, GARAGE) and in the library's list
    CHECK(listed(greek));
    CHECK(listed(zero));
    files::BuildSummary s;
    REQUIRE(lib.summary(greek, s));
    CHECK(s.user);

    // loaded by name: the document is that file, and the recent files keep it as text and give it back
    std::vector<std::string> warnings;
    REQUIRE(lib.load(doc, greek, warnings, error));
    CHECK(u8name(doc.file()) == greek + ".json");
    const std::vector<std::string> kept = doc.recent().save();
    REQUIRE_FALSE(kept.empty());
    CHECK(kept.front().size() >= greek.size() + 5);
    CHECK(kept.front().compare(kept.front().size() - greek.size() - 5, std::string::npos, greek + ".json") == 0);
    files::RecentFiles back;
    back.load(kept);
    REQUIRE_FALSE(back.list().empty());
    CHECK(back.list().front() == doc.file());

    // saved under a name with the zero-width space: exactly that file, no other spelling of it, and listed again
    REQUIRE(lib.save(doc, zero + " 2", error));
    CHECK(has(names(), zero + " 2.json"));
    CHECK(names().size() == 4);   // plain, the two copies, and this one: nothing written under a code page's reading
    CHECK(listed(zero + " 2"));
    CHECK(doc.title() == zero + " 2");
    REQUIRE(lib.load(doc, zero + " 2", warnings, error));
    CHECK(u8name(doc.file()) == zero + " 2.json");

    // and saved under a Greek name: that file, listed, and opened by it
    REQUIRE(lib.save(doc, greek + " 2", error));
    CHECK(has(names(), greek + " 2.json"));
    CHECK(names().size() == 5);
    CHECK(listed(greek + " 2"));
    REQUIRE(lib.load(doc, greek + " 2", warnings, error));
    CHECK(u8name(doc.file()) == greek + " 2.json");
    CHECK(doc.title() == greek + " 2");

    // and deleted by its name
    REQUIRE(lib.remove(greek, error));
    CHECK_FALSE(has(names(), greek + ".json"));
    CHECK_FALSE(listed(greek));
}

// The helpers never throw (the lead, 21 Dec). Text that is not UTF-8 (a remembered build or a recent file written by
// the code before 21 Dec in the code page: "Jos\xE9") names no file: files::pathOf gives the empty path, and each caller
// says "not found" in its own words. A file in the builds folder whose name is not text is not offered as a build.
// What Linux shows: the text half, and a name of bytes that are not UTF-8 (Linux's own way of a name that is not text).
// What only Windows shows: fs::path(std::u8string) and path::u8string() THROWING there (on text that is not UTF-8, on
// a name that is not UTF-16: the case makes one, a lone surrogate, on Windows alone).
TEST_CASE("shell: names that are not text: no path, no build, nothing thrown", "[shell][files][library][sharedsim]")
{
    // the text half
    CHECK(files::isUtf8("plain"));
    CHECK(files::isUtf8("\xCE\x94\xCE\xAD\xCE\xBB\xCF\x84\xCE\xB1 zero\xE2\x80\x8Bwidth \xF0\x9F\x9A\x97"));
    CHECK_FALSE(files::isUtf8("Jos\xE9"));          // Latin-1, the old code's way on Windows 1252
    CHECK_FALSE(files::isUtf8("\xC0\xAF"));         // an overlong '/'
    CHECK_FALSE(files::isUtf8("\xED\xA0\x80"));     // a surrogate written as UTF-8
    CHECK_FALSE(files::isUtf8("\xF4\x90\x80\x80")); // over U+10FFFF
    CHECK_FALSE(files::isUtf8("\xE2\x80"));         // cut short
    CHECK(files::pathOf("Jos\xE9.json").empty());
    CHECK_FALSE(files::pathOf("Jos\xC3\xA9.json").empty());
    // the conversions written out, on every platform: Windows' own names are UTF-16, shown here through char16_t
    std::string out;
    CHECK(files::utf16ToUtf8(u"\u0394\u03AD v8 zero\u200Bwidth \U0001F697", out));   // a pair: the car, U+1F697
    CHECK(out == "\xCE\x94\xCE\xAD v8 zero\xE2\x80\x8Bwidth \xF0\x9F\x9A\x97");
    const char16_t lone[] = { u'o', u'd', u'd', 0xD800, u'.', 0xDC00, 0 };            // a high alone, a low alone
    CHECK_FALSE(files::utf16ToUtf8(lone, out));
    CHECK(out == "odd\xEF\xBF\xBD.\xEF\xBF\xBD");                                  // each U+FFFD
    CHECK(files::bytesToUtf8("Jos\xC3\xA9", out));
    CHECK(out == "Jos\xC3\xA9");
    CHECK_FALSE(files::bytesToUtf8("Jos\xE9!", out));
    CHECK(out == "Jos\xEF\xBF\xBD!");
    CHECK_FALSE(files::bytesToUtf8("\xED\xA0\x80", out));                            // a surrogate written as UTF-8
    std::string why;
    CHECK_FALSE(files::BuildLibrary::validName("Jos\xE9", why));
    CHECK(why.find("text") != std::string::npos);

    const fs::path user = freshFolder("not-text");
    const fs::path shipped = fs::path(TEE_SOURCE_DIR) / "content" / "builds";
    const files::BuildLibrary lib(shipped, user);
    const auto sim = simulator();
    files::BuildFile doc(sim->build());
    std::string error;
    std::vector<std::string> warnings;
    files::BuildSummary s;
    CHECK_FALSE(lib.summary("Jos\xE9", s));
    CHECK_FALSE(lib.load(doc, "Jos\xE9", warnings, error));
    CHECK_FALSE(lib.save(doc, "Jos\xE9", error));
    CHECK_FALSE(doc.saveAs(files::pathOf("Jos\xE9.json"), BuildPart::Whole, error));   // the empty path: no file
    std::error_code ec;
    CHECK(fs::is_empty(user, ec));                                                     // nothing written anywhere

    // the recent files: an old entry that is not text is left out, the rest kept
    REQUIRE(lib.save(doc, "kept", error));
    files::RecentFiles recent;
    recent.load({ files::utf8(user / "kept.json"), "Jos\xE9.json" });
    REQUIRE(recent.list().size() == 1);
    CHECK(recent.list().front() == user / "kept.json");

    // a file in the builds folder whose name is not text: not offered, nothing thrown, the rest listed
#ifdef _WIN32
    const fs::path odd = user / fs::path(std::wstring(L"odd\xD800.json"));   // a lone surrogate: NTFS allows it
#else
    const fs::path odd = user / fs::path(std::string("odd\xE9.json"));      // bytes that are not UTF-8
#endif
    fs::copy_file(user / "kept.json", odd, ec);
    if (ec || !fs::exists(odd, ec))
    {
        WARN("this file system refuses a name that is not text (macOS's APFS does): its half is not shown here");
        return;
    }
    std::string name;
    CHECK_FALSE(files::nameText(odd, name));
    CHECK(files::utf8(odd.filename()) == files::kNotText);
    CHECK(files::utf8OrEmpty(odd).empty());
    // the whole builds (what the assistant lists: card A's X-063) KEEP it, with the other builds, its name never
    // thrown over: its own bytes on Linux and macOS (the assistant marks them with U+FFFD itself), and on Windows the
    // name made by hand with U+FFFD for the lone surrogate (the lead's ruling, 21 Dec)
    std::size_t whole = 0, all = 0;
    for (const files::WholeBuild& b : lib.wholeBuilds(doc.build().fields()))
        if (b.file == odd)
        {
            ++whole;
#ifdef _WIN32
            CHECK(b.name == "odd\xEF\xBF\xBD");
#else
            CHECK(b.name == "odd\xE9");
#endif
        }
        else if (b.user)
            CHECK(b.name == "kept");
    CHECK(whole == 1);
    // the library's list (and GARAGE's scan) leave it out: a card is opened by its id, and that name is none
    for (const files::BuildSummary& b : lib.list())
    {
        CHECK(files::isUtf8(b.name));
        all += b.file == odd ? 100 : (b.user ? 1 : 0);
    }
    CHECK(all == 1);   // "kept" alone of the user's
}
