// shell/files/BuildFiles.h: builds on disk (docs/plan/w1-b-shell.md, slice 2, item 9). A build is card C's tee::Build
// (host/include/tee/Build.h), its file the format of docs/formats.md ("tee-build"). Three things here:
//
//   BuildFile     the open document: which file it came from, which part, whether it has changed since it was loaded or
//                 saved (the dirty flag: the Spec's hash, the name and the notes), and the commands a File menu has:
//                 new, open, save, save as, and a part (engine, car, tune) loaded or saved apart from the rest.
//   RecentFiles   the files opened or saved last, newest first, at most ten; the settings file keeps them.
//   BuildLibrary  the builds a person can pick by name (the GARAGE workspace's): the shipped ones (content/builds, read
//                 only) and the user's own (Presets::userDirectory(), or TEE_USER_DIR): list, a summary of each read
//                 from its file without loading it, load, save, duplicate, delete. The user's own are the only ones
//                 written or deleted; a shipped build saved is saved as the user's.
//
// UI thread only: everything here touches the disk. The open dialogs are the window's (app/Main.cpp, FunkGui's
// HostServices::chooseFiles); nothing here knows of a window.
#pragma once

#include "tee/Build.h"

#include <cstdint>
#include <filesystem>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace tee::files
{
    namespace fs = std::filesystem;

    // A file's name as text, and text as a file's name: UTF-8 on every system (C++20's u8string). path::string() and
    // generic_string() are the system's narrow encoding: on Windows the ANSI code page, which THROWS (system_error) on a
    // character it cannot map, such as a Greek letter under code page 1252, a zero-width space, or an emoji; and
    // fs::path(std::string) reads the bytes in that code page, so a UTF-8 name becomes another file's. Every place in
    // the shell where a file's name becomes words (a list, a message, the settings) or words become a file's name (a
    // build's name, the chooser's result, the remembered build) goes through these.
    //
    // NONE OF THEM THROWS (the lead, 21 Dec). The standard ones do on Windows: fs::path(std::u8string) on text that is
    // not UTF-8 (a remembered build written by the old code in the code page: "Jos\xE9"), path::u8string() on a name
    // that is not UTF-16 (NTFS allows a lone surrogate). On Linux and macOS a name is bytes, which may not be UTF-8.
    //   pathOf    text that is not UTF-8: the EMPTY path, which every caller takes for "no such file" in its own words
    //   nameText  a name that cannot be UTF-8: false (the library does not offer that file as a build: it would not
    //             open by any name it could show)
    //   utf8      the same, never failing: such a name in words is kNotText (for a message, never a name to look up)
    std::string utf8(const fs::path& p);            // the path as UTF-8, its separators the system's
    std::string utf8Generic(const fs::path& p);     // the same with '/' between folders on every system
    bool nameText(const fs::path& p, std::string& out, bool generic = false);
    std::string utf8OrEmpty(const fs::path& p);     // the name as UTF-8, or "" when it is not text (a name to keep)
    fs::path pathOf(const std::string& utf8);       // UTF-8 text as a path; not UTF-8: the empty path
    bool isUtf8(const std::string& text);           // well-formed UTF-8 (no overlong form, surrogate or code over U+10FFFF)
    // The conversions written out, tested on every platform (Windows' own names are UTF-16): false when the input is not
    // text (a lone surrogate; bytes that are not UTF-8), `out` then holding U+FFFD in each such place.
    bool utf16ToUtf8(std::u16string_view in, std::string& out);
    bool bytesToUtf8(std::string_view in, std::string& out);
    inline constexpr const char* kNotText = "(a name that is not text)";

    class RecentFiles
    {
    public:
        static constexpr std::size_t kMost = 10;

        const std::vector<fs::path>& list() const noexcept { return files_; }
        // To the front (once; a path already there moves); the oldest past kMost go.
        void add(const fs::path& file);
        void remove(const fs::path& file);
        // Those that are no longer there go.
        void prune();
        // As the settings file keeps them (a string a path), and back.
        std::vector<std::string> save() const;
        void load(const std::vector<std::string>& files);

    private:
        std::vector<fs::path> files_;
    };

    class BuildFile
    {
        struct Mark
        {
            std::uint64_t hash = 0;
            std::string name, notes;
            std::string sources;   // each field's source (Build::sourcesText): a note outside the hash, still the file's
            bool operator==(const Mark&) const = default;
        };

    public:
        explicit BuildFile(tee::Build& build);

        tee::Build& build() noexcept { return build_; }
        // The file the build was last opened from or saved to (empty: none yet, an untitled build).
        // It goes with the document: an undo that takes back an open, or a load, brings back the file of the build it
        // brings back, and whether that one is saved (Build::document; docs/handoffs/fp-stamps.md).
        const fs::path& file() const { return here().file; }
        // Changed since it was loaded, saved or made new.
        bool dirty() const;
        // What dirty() compares with is the build as it is now (after a load the application makes itself).
        void markClean();
        // The bake's own write of its tables (the build's hash `before` it, `after` it): a build that had nothing unsaved
        // (its hash, name, notes and fields' sources as marked) stays clean, the tables a reload bakes again (the lead's
        // ruling, 30 Nov: a build dirty only from the bake is clean); one with the owner's unsaved changes stays dirty
        // and the tables ride with its next save.
        void absorbBake(std::uint64_t before, std::uint64_t after);

        // The build as a person sees it now, for a question about it that is answered later ("discard the unsaved
        // changes?"): still() says whether it is that build yet. The bake's own writes meanwhile change nothing of it
        // (absorbBake moves it on, as the clean mark). By what the build holds, not by its undo steps: a wheel's burst
        // still open at the question gets its step half a second after it, and nothing has changed (VER-E, 24 Dec).
        class Seen
        {
            friend class ::tee::files::BuildFile;
            Mark mark;
        };
        std::shared_ptr<const Seen> see();
        bool still(const Seen& seen) const { return now() == seen.mark; }

        // The values `file` still has that this build does not, since the load cut or refused them, when `file` is the one
        // the build came from: a save over it would lose them, so the caller asks once (docs/handoffs/fp-load-warnings.md).
        // Empty for any other file, once it was written, and for a value edited since the load (the person's own now).
        std::vector<LoadNote> cutIn(const fs::path& file) const;

        // Every field to its default, no file, clean (one undo step, as Build::reset).
        void makeNew();
        // Reads a whole build, or a part's file into its sections (`part` must be the file's own, else it is refused).
        // A whole build becomes the file; a part leaves the file as it was and makes the build dirty. False, with
        // `error`; `warnings` gets what was kept unread or out of range. The recent files get the file.
        bool open(const fs::path& file, BuildPart part, std::vector<std::string>& warnings, std::string& error);
        // Writes the build to file() (false, "no file yet", for an untitled build: the caller asks for one).
        bool save(std::string& error);
        // Writes it to `file` (".json" added when it has no extension); a whole build becomes that file and clean. A
        // part is written alone and changes neither the file nor the flag.
        bool saveAs(const fs::path& file, BuildPart part, std::string& error);

        // For a save whose name comes later (the system's chooser): the build as it is when it is asked for. Claude can
        // change it, or load another, while the chooser is open; the name was given to this one.
        class Taken
        {
            friend class ::tee::files::BuildFile;
            std::string text;              // Build::save, the whole build
            std::shared_ptr<const Seen> seen;
            std::uint64_t document = 0;
            fs::path cutFile;              // the file `cut` is of
            std::vector<LoadNote> cut;     // what cutIn said then
        };
        Taken take();
        std::vector<LoadNote> cutIn(const Taken& taken, const fs::path& file) const;
        enum class Saved
        {
            no,         // not written: `error`
            all,        // the document as it is: as saveAs (the bake's tables written meanwhile ride with it)
            earlier,    // the same build, edited since: that file is its file, and what came since is unsaved
            other       // another build is open now: the one taken is written, and the open one is as it was; but if that
                        // file was its own, it has none any more and is unsaved (its file holds the other)
        };
        Saved saveAs(const Taken& taken, const fs::path& file, BuildPart part, std::string& error);

        RecentFiles& recent() noexcept { return recent_; }

        // The window's title: "name *" (the star when dirty).
        std::string title() const;

    private:
        Mark now() const;
        static bool nameFile(const fs::path& given, fs::path& file, std::string& error);   // ".json", its folder made

        // A document the build is or was (an undo may bring it back): its file and what that file holds.
        struct Paper
        {
            fs::path file;
            Mark clean;
            bool asRead = false;      // the file as it was read: nothing was written over it since
            std::uint64_t line = 0;   // the document this one is a reading of: a file opened again keeps its first's
        };
        Paper& here() const;                                                        // the build's own now
        void wrote(std::uint64_t document, const fs::path& file, Mark holds);       // `document` was saved there

        tee::Build& build_;
        mutable std::map<std::uint64_t, Paper> papers_;   // by Build::document
        mutable std::uint64_t last_ = 0;                  // the one here() gave last
        std::vector<std::weak_ptr<Seen>> seen_;   // those a question still holds
        RecentFiles recent_;
    };

    // A build in the library, read from its file's head without loading it.
    struct BuildSummary
    {
        std::string name;              // what list() and load() call it: the file's name without .json
        std::string title;             // the build's own "name" in the file ("" : none)
        std::string notes;
        std::string part;              // "" for a whole build, else "engine", "car" or "tune"
        std::string layout;            // spec.engine.layout, as the file has it ("V8 crossplane"; "" : not said)
        double displacement = 0.0;     // spec.engine.displacement, m^3 (0: not said)
        std::string boost;             // spec.boost.kind ("Natural", "Turbo", ...)
        bool user = false;             // the user's own (else shipped)
        fs::path file;
        fs::file_time_type modified{};
    };

    // A whole build of the library by its folder-qualified name (BuildLibrary::wholeBuilds).
    struct WholeBuild
    {
        std::string name;              // "default", "archetypes/flat-plane-v8-45": the path under its folder, "/"
                                       // between folders, without .json (top-level and the user's: the file's stem)
        fs::path file;
        bool user = false;             // the user's own (else shipped)
    };

    class BuildLibrary
    {
    public:
        // The test suite's fixtures under the shipped folder (combo/: the combination archetypes, their pack and the
        // fuzzer's findings, builds reduced until they diverge): never a build a person opens. The rule for which files
        // are builds an owner can open is this class's; GARAGE (app/GarageLibrary) and the assistant read it.
        static constexpr const char* kFixtureFolders[] = { "combo" };
        // Whether `relative` (a path under the shipped folder) lies in a fixture folder.
        static bool isFixture(const fs::path& relative);

        // `shipped` may be empty (none); `user` is made when first written to.
        BuildLibrary(fs::path shipped, fs::path user);

        const fs::path& shippedDirectory() const noexcept { return shipped_; }
        const fs::path& userDirectory() const noexcept { return user_; }

        // The whole builds (not the parts' folders): shipped first, then the user's, each by name. A user's build of
        // a shipped one's name is listed once, as the user's.
        std::vector<BuildSummary> list() const;
        // Every whole build a person can open: the shipped folder's, recursively (its folders included: archetypes/,
        // ...; the fixtures never), each by its folder-qualified name, then the user's folder's (its top, as list()).
        // Whole against part as GARAGE decides it (readContents with `fields`: a file that says its part, or whose
        // fields all lie in one part's sections, is that part, not listed). A user's build of a top-level shipped
        // one's name is listed once, as the user's. Sorted by name, shipped first.
        std::vector<WholeBuild> wholeBuilds(const Fields& fields) const;
        // One by name: a top-level or user's name, or a folder-qualified one ("archetypes/flat-plane-v8-45"). False
        // when there is none, or it is a fixture.
        bool summary(const std::string& name, BuildSummary& out) const;
        // Into `file` (the open document), by name (as summary() takes it). As BuildFile::open. A fixture is refused,
        // and so is a part (by readContents with the document's fields), each with the reason in words.
        bool load(BuildFile& file, const std::string& name, std::vector<std::string>& warnings, std::string& error) const;
        // The open build saved in the user's folder as `name` (its "name" set to it); the document becomes that file.
        bool save(BuildFile& file, const std::string& name, std::string& error) const;
        // A copy of `name` as `as` in the user's folder (false when `as` is there already).
        bool duplicate(const std::string& name, const std::string& as, std::string& error) const;
        // The user's build of that name, gone (a shipped one is refused).
        bool remove(const std::string& name, std::string& error) const;

        // Whether `name` can be a build's file name: not empty, no separator, no character a file system refuses.
        static bool validName(const std::string& name, std::string& why);

    private:
        fs::path find(const std::string& name, bool& user, std::string* why = nullptr) const;

        fs::path shipped_, user_;
    };

    // The summary of the build in `file` (false: not a build this can read).
    bool readSummary(const fs::path& file, BuildSummary& out);
    // A file in a builds folder whose name is not text is not offered as a build: said once a run, on the console.
    void notTextOnce(const fs::path& folder);

    // What a build's file sets: the indexes (in fields.all()) of the Spec fields it gives a value for, in the Spec's
    // order, and the part it holds: its "part" when it says one (`declared` true), else the smallest part whose
    // sections hold every field it sets (a file of the valve section alone is the engine's), else the whole.
    struct FileContents
    {
        std::vector<int> fields;
        BuildPart part = BuildPart::Whole;
        bool declared = false;
        std::string name, notes;
    };
    bool readContents(const fs::path& file, const Fields& fields, FileContents& out, std::string& error);
    // The same of a build's text already read (`file`: its name, for the words). False: the text is no build.
    bool contentsOf(const std::string& text, const fs::path& file, const Fields& fields, FileContents& out, std::string& error);
    // A file's whole text. False: it could not be opened or read just now (another program may hold it), which says nothing of
    // what it is.
    bool readText(const fs::path& file, std::string& text);

    // The fields `contents` names, from `file` into `build` (one undo step), and no other: a part that names a few
    // fields of its sections (a camshaft) changes those, where Build::loadFile with the part would put the rest of
    // the part's sections back to their defaults. Only the fields in `part`'s sections.
    bool applyFields(tee::Build& build, const fs::path& file, const FileContents& contents, BuildPart part,
                     std::vector<std::string>& warnings, std::string& error);

    // A copy of a build's file at `to`, its "name" `newName`. False when `to` exists or cannot be written.
    bool copyBuild(const fs::path& from, const fs::path& to, const std::string& newName, std::string& error);
}
