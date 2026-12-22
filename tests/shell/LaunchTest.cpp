// tests/shell/LaunchTest.cpp: which build the window opens with (app/Launch.h): a --preset's (nothing here), none with
// --reference, the remembered one, else the first build (content/builds/first.json, or --first-build), else none. The
// window itself is shell.window.first and shell.window.last (tests/shell/CMakeLists.txt).
#include "Launch.h"

#include "Engine.h"
#include "Script.h"
#include "files/BuildFiles.h"
#include "player/SimAdapter.h"
#include "support/SharedSim.h"

#include <catch2/catch_test_macros.hpp>

#include <cstdlib>
#include <exception>
#include <filesystem>
#include <fstream>
#include <memory>
#include <string>

using namespace tee;
namespace fs = std::filesystem;

namespace
{
    fs::path freshContent()
    {
        const fs::path dir = fs::path(TEE_SOURCE_DIR) / "out" / "shell" / "launch" / "content";
        std::error_code ec;
        fs::remove_all(dir, ec);
        fs::create_directories(dir / "builds", ec);
        return dir;
    }
}

TEST_CASE("app: the build a launch opens: preset, reference, the remembered one, the first build, none", "[app][launch]")
{
    const fs::path content = freshContent();
    const fs::path first = content / "builds" / "first.json";
    const fs::path last = content / "builds" / "mine.json";
    std::ofstream(last) << "{}";
    app::Options o;

    // no first build shipped, nothing remembered: none (the simulator's defaults, as before)
    app::LaunchBuild l = app::chooseLaunchBuild(o, false, "", content);
    CHECK(l.file.empty());
    CHECK(std::string(l.what).find("none") == 0);

    // the first build, once content has it
    std::ofstream(first) << "{}";
    l = app::chooseLaunchBuild(o, false, "", content);
    CHECK(l.file == first);
    CHECK(std::string(l.what) == "the first build");
    CHECK(l.first);

    // the remembered build comes first; a remembered file that is gone does not
    l = app::chooseLaunchBuild(o, false, last.string(), content);
    CHECK(l.file == last);
    CHECK(std::string(l.what) == "the last build");
    CHECK_FALSE(l.first);
    l = app::chooseLaunchBuild(o, false, (content / "gone.json").string(), content);
    CHECK(l.file == first);

    // a remembered build whose name is not text (the code before 21 Dec wrote it in the code page): the first build,
    // and it says why (files::pathOf names no file; nothing throws)
    {
        const app::LaunchBuild odd = app::chooseLaunchBuild(o, false, (content / "builds").string() + "/Jos\xE9.json", content);
        CHECK(odd.file == first);
        CHECK(std::string(odd.what).find("not text") != std::string::npos);
    }

    // a machine's run, its settings not chosen for it: no build (not the person's, and not the first build unless named)
    const char* chosen = std::getenv("TEE_SETTINGS_DIR");
    if (chosen == nullptr || chosen[0] == '\0')
        CHECK(app::chooseLaunchBuild(o, true, last.string(), content).file.empty());
    CHECK(app::chooseLaunchBuild(o, true, "", content).file.empty());
    app::Options named = o;
    named.firstBuild = first.string();
    CHECK(app::chooseLaunchBuild(named, true, "", content).file == first);

    // --first-build in place of content's; one that is not there: none
    app::Options given = o;
    given.firstBuild = last.string();
    CHECK(app::chooseLaunchBuild(given, false, "", content).file == last);
    given.firstBuild = (content / "nowhere.json").string();
    CHECK(app::chooseLaunchBuild(given, false, "", content).file.empty());

    // --reference: none, whatever is remembered
    app::Options reference = o;
    reference.reference = true;
    CHECK(app::chooseLaunchBuild(reference, false, last.string(), content).file.empty());

    // --preset: none here (the preset is applied before the window)
    app::Options preset = o;
    preset.preset = "v8";
    CHECK(app::chooseLaunchBuild(preset, false, last.string(), content).file.empty());

    // no content at all: none
    CHECK(app::chooseLaunchBuild(o, false, "", fs::path()).file.empty());
}

// "Open With" on Windows and Linux gives the build as a bare argument, the narrow code page's text, while the route it
// takes (WindowCommands::openDropped) takes UTF-8. Before, on a Windows whose code page is not UTF-8, "Jos\xE9.json" was
// no UTF-8 name and was not opened. ONLY A WINDOWS RUNNER SHOWS THAT (this program carries no manifest; the letter is one
// that code page 1252 holds, as the argument must be): elsewhere the two texts are the same bytes.
TEST_CASE("app: a build given on the command line is named in UTF-8, whatever the code page", "[app][launch]")
{
    const std::string utf8 = "builds/Jos\xC3\xA9.json";
    CHECK(app::givenAsText("builds/plain.json") == "builds/plain.json");
    std::string narrow;
    try
    {
        narrow = files::pathOf(utf8).string();
    }
    catch (const std::exception&)
    {
        WARN("this machine's code page does not hold the letter: nothing to show here");
        return;
    }
    CHECK(files::pathOf(app::givenAsText(narrow)) == files::pathOf(utf8));
#ifndef _WIN32
    // bytes that are no text stay as they were given, so that the refusal names them
    CHECK(app::givenAsText("Jos\xE9.json") == "Jos\xE9.json");
#endif
}

// A script's text is UTF-8 (as its `drop` already took it): `open` names a file by files::pathOf. Before, it was read in
// the narrow code page: on a Windows whose page is not UTF-8 this Greek name was another file's (that half shows on a
// Windows runner alone), and bytes that are no text were taken for a name on Linux.
TEST_CASE("app: a script's open names its build in UTF-8; a name that is not text opens nothing",
          "[app][launch][sharedsim]")
{
    std::string errors;
    const std::unique_ptr<player::SimAdapter> sim = test::sharedAdapter(errors);
    INFO(errors);
    REQUIRE(sim != nullptr);
    files::BuildFile doc(sim->build());
    const fs::path dir = fs::path(TEE_SOURCE_DIR) / "out" / "shell" / "launch" / "script-open";
    std::error_code ec;
    fs::remove_all(dir, ec);
    fs::create_directories(dir, ec);
    const fs::path shipped = fs::path(TEE_SOURCE_DIR) / "content" / "builds" / "v8.json";
    const fs::path greek = dir / fs::path(u8"\u0394\u03AD\u03BB\u03C4\u03B1.json");
    fs::copy_file(shipped, greek, ec);
    REQUIRE_FALSE(ec);
    app::ScriptEvent e;
    e.kind = app::ScriptEvent::Kind::open;
    e.name = files::utf8(greek);
    CHECK(app::openInScript(&doc, e) == 0);
    CHECK(doc.file() == greek);

    e.name = files::utf8(dir) + "/odd\xE9.json";
#ifndef _WIN32
    fs::copy_file(shipped, fs::path(e.name), ec);       // (there to be opened, where the file system takes such a name)
#endif
    CHECK(app::openInScript(&doc, e) == 1);             // a failure of the run's, not a note in it
    CHECK(app::openInScript(nullptr, e) == 1);
    CHECK(doc.file() == greek);
}

// The words when sim/ is missing name the folder looked in. Before, path::string() threw on a folder outside the code
// page instead of saying so (a Windows runner's to show, as above).
TEST_CASE("app: the missing simulator's words name a folder outside the code page as it is", "[app][launch]")
{
    const std::string said = app::noSimWords("engine.fm", fs::path(u8"\u0394\u03AD\u03BB\u03C4\u03B1") / "bin");
    CHECK(said.find("sim/engine.fm") != std::string::npos);
    CHECK(said.find("\xCE\x94\xCE\xAD\xCE\xBB\xCF\x84\xCE\xB1") != std::string::npos);
    CHECK(said.find("bin") != std::string::npos);
}
