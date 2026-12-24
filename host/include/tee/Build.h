// host/include/tee/Build.h: the document: what the machine is, as values by path in SI, the truth on the UI thread of
// which the simulator's Spec is a copy (02-contracts.md, sections 7 and 8).
//
//   tee::Build build(host.fields());                       // every field at its default
//   build.load(text, tee::BuildPart::Whole, warnings, error);
//   build.attach(&host);                                   // sends every value; then each change as it is made
//   build.beginGesture();  build.set("spec.engine.bore", 0.1);  build.endGesture();
//   build.undo();
//   std::string json = build.save();
//
// A value is the field's numbers in SI: one for a number, a switch or a choice (its index from the range's minimum);
// an array's elements; a table's own fields one after the other (a curve's x[16], y[16], n; a map's x[16], y[16],
// z[16][16], nx, ny). Every write is clamped to the field's range (a table's points are taken as given). Paths are the
// Fields' ("spec.engine.bore"); "engine.bore" is taken too.
//
// The file (docs/formats.md, "A build"): {"format": "tee-build", "version": 1, "name", "notes", "sources" (each
// field's source, a note beside its value: below), "spec": {...}}, the
// Spec nested by section, numbers as numbers, choices by name, switches as true and false, arrays as arrays, a curve
// as {"x": [...], "y": [...]} and a map as {"x": [...], "y": [...], "z": [[...], ...]} (z[i] the row at x[i]), each
// only as long as its points in use. A field the file lacks takes its default; a field the program lacks is kept and
// written back (a newer build opened by an older application loses nothing), with one warning. A part (the engine,
// the car, the tune) is saved and loaded alone: loading one touches only its sections.
//
// Undo and redo are by gesture: the changes made between beginGesture and endGesture (a knob's drag, a file loaded)
// are one step. Outside a gesture each change is a step of its own. A gesture that ends where it began is no change: no
// step, the redo stack as it was, and the source of a field it moved and put back still there.
//
// Threads: the UI thread's (or one thread's): no lock inside.
#pragma once

#include "tee/Fields.h"

#include <atomic>
#include <cstdint>
#include <filesystem>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace tee
{
    class SimHost;

    enum class BuildPart
    {
        Whole,
        Engine,   // spec.engine, valve, intake, boost, exhaust and fuel: the machine without the car and the tune
        Car,      // spec.car
        Tune,     // spec.ecu
    };

    const char* partName(BuildPart part) noexcept;
    bool partFromName(std::string_view name, BuildPart& part) noexcept;
    // Whether a section belongs to a part (every section is in Whole; env and sound in no other).
    bool inPart(std::string_view section, BuildPart part) noexcept;
    // Whether a field is saved and loaded: not a hidden one (working state), save a hidden fingerprint (unit "hash").
    bool inFile(const FieldInfo& f) noexcept;

    class Build;

    // A line of what the last load of a build found in its file (Build::loadNotes): a value the build could not take as the
    // file has it, or something the file holds that this program does not know.
    struct LoadNote
    {
        enum class Kind : unsigned char
        {
            cut,         // out of its range, cut to it: `had`, `has`
            whole,       // in its range and not a whole number, where the field takes one: `had`, `has`
            kind,        // not a value of its kind: the default, `has` (`had` is not a number)
            refused,     // a bore under the least stated: derived, 0
            shortened,   // a list longer than the field: `had` entries, the first `has` read
            kept,        // a field this program does not know, kept and written back
            other        // what is said of the file and not of a field: `line`
        };
        Kind kind = Kind::other;
        std::string path;              // the field's ("spec.engine.idleTrim"); empty for `other`
        std::size_t index = 0;         // the element, in an array
        double had = 0.0, has = 0.0;
        std::vector<double> made;      // `kind` and `shortened`: the whole field as the load left it
        std::string line;              // `other`'s words
        bool file = false;             // came with a whole build (not with a part loaded into it)
        bool spent = false;            // the field was edited since: its value is the person's own (undo: the note again)
        std::uint64_t load = 0;        // the load it came with (Build::loads)
        std::uint64_t id = 0;          // its own number, never given again
        // The build's value is not the file's.
        bool changed() const noexcept { return kind != Kind::kept && kind != Kind::other; }
    };

    // A gesture held by its owner's lifetime (the lead's ruling, 22 Dec, on IE-1's find: a row remade under the wheel's
    // burst left its gesture open for good, and with undo refused in a gesture, Undo was dead for the session). Made by
    // Build::gesture(), which begins it; ended once, by end() or by the scope's end, whichever comes first: a row that
    // holds one cannot leave its gesture open by being destroyed. Move-only; a moved-from scope ends nothing.
    // It ends only its own gesture (IE-1, 22 Dec: an owner whose gesture was closed over its head, by closeAllGestures,
    // must not end another's begun since): each level has its own number, and a scope whose level is no longer open ends
    // nothing. A scope ends its own level alone: an outer scope gone before an inner one leaves the gesture open, the
    // inner's, and the one step ends with the last of them (so `x = b.gesture();` over an open x leaves one level open:
    // the new one is begun inside the old before the old is ended). A bare endGesture ends the innermost bare level, never
    // a scope's while a bare one is open (H2, 22 Dec: AppFrame's bare gesture round a call in which an item begins a scope
    // and keeps it).
    // The Build must outlive the scope (IE-2, 22 Dec): a scope held by an item that outlives its document, or ended
    // through an object already gone, is the holder's fault, as any dangling reference.
    // The bare beginGesture/endGesture stay for the callers that pair them themselves.
    class GestureScope
    {
    public:
        GestureScope() noexcept = default;
        GestureScope(GestureScope&& other) noexcept : build_(other.build_), level_(other.level_) { other.build_ = nullptr; }
        GestureScope& operator=(GestureScope&& other) noexcept;
        GestureScope(const GestureScope&) = delete;
        GestureScope& operator=(const GestureScope&) = delete;
        ~GestureScope() { end(); }
        // Ends the gesture now (once). Never throws: should endGesture fail for memory (its step's room), the gesture is
        // taken back whole (abandonGesture) and closed, so no level is left open behind a scope that is gone.
        void end() noexcept;
        bool active() const noexcept { return build_ != nullptr; }

    private:
        friend class ::tee::Build;
        GestureScope(Build& build, std::uint64_t level) noexcept : build_(&build), level_(level) {}
        Build* build_ = nullptr;
        std::uint64_t level_ = 0;   // the number of the level it began (Build::gestureLevels_)
    };

    class Build
    {
    public:
        explicit Build(const Fields& fields);

        const Fields& fields() const noexcept { return *fields_; }

        std::string name;
        std::string notes;

        // ---- values ---------------------------------------------------------------------------------------------
        // The Spec field of that path (with or without "spec."), or -1.
        int fieldOf(std::string_view path) const noexcept;
        // A number, an element of an array (`index`), a switch (0 or 1), a choice (its index). 0 for no such field.
        double get(std::string_view path, std::size_t index = 0) const noexcept;
        // Sets one (clamped). False when there is no such Spec field or element.
        bool set(std::string_view path, double value, std::size_t index = 0);
        // Whether a person's input of `value` for `path` is taken (an inspector asks before Build::set): false for a stated
        // bore under its least (Fields.h: statedLeast), with the reason in `why`. Build::set itself takes any value (a
        // timeline's, a fuzzer's: the program raises such a bore), and Build::load refuses one from a file.
        bool accepts(std::string_view path, double value, std::string* why = nullptr) const;
        // A choice by its name.
        bool setChoice(std::string_view path, std::string_view choice);
        // A field's values whole, laid out as above; setValues takes them (the count must be the field's).
        const std::vector<double>& values(int field) const;
        bool setValues(int field, std::vector<double> values);
        // A write that is not the owner's (the calibration bake's: a table baked, or one set aside): sent as any
        // change, but outside the undo journal. No step is made, it joins no open gesture, and redo is kept, so undo
        // and redo go on taking back and bringing back the owner's own edits, and undoStep() does not move. (The lead's
        // ruling, 30 Nov: a table the owner never set is not theirs to undo.) A step of the owner's that holds the same
        // field still puts its own value back when undone or redone. False as setValues.
        bool setValuesOutside(int field, std::vector<double> values);
        // A curve from its points (at most 16), a map from its axes and z[i][j] at x[i], y[j].
        bool setCurve(std::string_view path, const std::vector<double>& x, const std::vector<double>& y);
        bool setMap(std::string_view path, const std::vector<double>& x, const std::vector<double>& y,
                    const std::vector<std::vector<double>>& z);
        // Every field of a part back to its default (one step).
        void reset(BuildPart part = BuildPart::Whole);

        // ---- undo -----------------------------------------------------------------------------------------------
        void beginGesture();
        void endGesture();
        // Take back the top step, or put back the last one taken back. False, nothing moved, when there is none, and while
        // a gesture is open (a knob held): its changes are not a step yet, and the values they are to be taken back to
        // are those of the steps under it. canUndo() and canRedo() say whether there is a step, open gesture or not.
        bool undo();
        bool redo();
        bool canUndo() const noexcept { return !undo_.empty(); }
        bool canRedo() const noexcept { return !redo_.empty(); }
        // Each step has an id, given when it is made (a gesture's when it ends), counted from 1 and never reused, kept
        // through undo and redo: what undo() would take back now (0: nothing), and what redo() would put back. A
        // caller that made a step (the assistant's card with its Undo) offers to undo it only while it is on top.
        // A rebind that keeps the steps (the same fields in the same order: a quality change) keeps their ids, so
        // undoStep() answers the same id after it; one that drops the steps drops their ids (0 until the next step).
        std::uint64_t undoStep() const noexcept { return undoIds_.empty() ? 0 : undoIds_.back(); }
        std::uint64_t redoStep() const noexcept { return redoIds_.empty() ? 0 : redoIds_.back(); }
        // Which document the build is: another number each time a whole build is loaded or reset into it, and the old one
        // again when undo takes that load back (redo: the new one), with the name, the notes and the unknown fields the
        // build had there. So what a caller keeps of a document (its file, whether it is saved: files::BuildFile) goes with
        // it. A load whose every value was already so makes no step, and is not taken back.
        std::uint64_t document() const noexcept { return document_; }
        // A gesture is open (beginGesture without its endGesture yet: a knob held): a change made now joins it.
        bool gestureOpen() const noexcept { return gestureDepth_ > 0; }
        // How many levels are open: 0 at rest. For tests: a scripted interaction that leaves it above 0 has leaked one.
        int gestureDepth() const noexcept { return gestureDepth_; }
        // beginGesture's twin: the gesture begun now, ended by the scope (GestureScope, above).
        [[nodiscard]] GestureScope gesture();
        // Ends every open level, as that many endGesture calls (one step, if the gesture changed something), and says
        // how many it closed: 0 at rest. For the frame's known safe moments (a document switched, a file loaded, the
        // window losing the focus with no button down): anything but 0 there is a begin whose end never came, a bug to
        // name (the caller logs it). Never called by Build itself: a gesture held for minutes is a real one, and a begin
        // while one is open is a nested gesture, not a leak. Should the outermost end fail for memory, the gesture is
        // taken back whole and closed, as GestureScope's end does, and counted: no level is left open.
        int closeAllGestures();
        // Take a gesture back as if it had never begun: a batch that failed part-way (the assistant's set_fields, a load
        // that threw). Every value and source it changed is put back (and sent), NO step is made or kept, nothing goes
        // on the redo stack, and the redo stack is put back as it was before the gesture began (its first change had
        // dropped it); undoStep() and redoStep() read as they did then. Two cases:
        // - a gesture is OPEN: all it holds is taken back, from its outermost beginGesture (a nested gesture's changes
        //   are its outer gesture's: an inner abandon takes back the outer's earlier changes too). The gesture stays
        //   open: each beginGesture still owes its endGesture (a caller's guard makes it), and a change made after
        //   joins it afresh, a step of its own when it ends only if it holds something.
        // - NO gesture is open, and the top undo step is the one a gesture just made, with nothing since (no change,
        //   undo, redo or new gesture): that step is taken back off the undo stack.
        // True when it took something back or a gesture was open (an empty one: nothing to put back); false when there
        // was nothing it may take back (a step made outside a gesture, or one another action followed: undo() is the
        // owner's way to those). Step ids are never reused: the next step's id is past the abandoned one.
        // What it covers: a throw between changes, and a throw inside one, since each change journals first (its
        // copies and its room in the gesture or on the undo stack made before the value is set: a failed allocation
        // there leaves the value, its source and the journal as they were). A throw in the send to the simulator, after
        // the change is journaled, leaves it made: this takes it back and sends again.
        bool abandonGesture();

        // ---- files ----------------------------------------------------------------------------------------------
        // Reads a build (or a part's file). False, with `error` saying what is wrong, when it is no build or not of
        // the part asked for; `warnings` gets what was kept unread and what was out of its range. One undo step.
        bool load(std::string_view json, BuildPart part, std::vector<std::string>& warnings, std::string& error);
        bool loadFile(const std::filesystem::path& file, BuildPart part, std::vector<std::string>& warnings,
                      std::string& error);
        // What the loads of this document found, whichever way it was loaded: a whole build's lines, a part's in place of
        // those of its sections. They go with the document: undo of a load brings back the list there was (redo: the new
        // one). An edit of a field spends its line, in the edit's own step; the bake's writes (setValuesOutside) do not.
        const std::vector<LoadNote>& loadNotes() const noexcept { return notes_; }
        // Whether the build still has what that load made of the value: the line is not spent, and the value is that one. (A
        // load of what the build already was makes no step, so undo and redo may pass over it with an earlier list's edits.)
        bool stands(const LoadNote& note) const noexcept;
        // How many loads were made into this build (undo takes none back): moves when there is something new to say.
        std::uint64_t loads() const noexcept { return loads_; }
        // For a caller that read the file with a build of its own and set these `fields` from it (files::applyFields), in
        // its gesture: `read`'s lines about them, in place of those there were.
        void noteLoaded(const std::vector<int>& fields, const std::vector<LoadNote>& read);
        std::string save(BuildPart part = BuildPart::Whole) const;
        bool saveFile(const std::filesystem::path& file, BuildPart part, std::string& error) const;
        // What the build holds that the program does not know: dotted paths under "spec", each with its JSON (a '.', a '['
        // or a backslash in a name itself has a backslash before it: "engine.a\.b" is engine's field "a.b").
        const std::map<std::string, std::string>& unknown() const noexcept { return unknown_; }

        // ---- each field's source (docs/formats.md, "sources"; docs/handoffs/c-build-sources.md) -------------------
        // A note beside a field's value: where it came from and how far it is trusted. Keyed by the field's path without
        // "spec." ("engine.bore"), as set_fields names it. Outside the Spec: never applied to a value, outside hash()
        // and every bake key. A path need not be a field's (a file's entry for a field this program does not have is
        // kept and written back). A person's edit of a field (any journaled write that changes its value) removes the
        // field's entry in the same undo step; a tool sets its own after its values, in its gesture. setValuesOutside
        // (the bake's) touches none. Each write is journaled: undo puts an entry back with its value.
        struct FieldSource
        {
            std::string source;       // the entry's "source" ("" when absent)
            std::string confidence;   // its "confidence" as written ("" when absent)
        };
        // The confidences, in their order of trust: published, derived, recalled, class, fitted, estimate.
        static const std::vector<std::string>& confidences();
        // One entry: false when the path has none (or the entry is not an object).
        bool source(std::string_view path, FieldSource& out) const;
        // Every entry that is an object, in path order.
        std::vector<std::pair<std::string, FieldSource>> sources() const;
        // Write one (the whole entry: {"source", "confidence"}); many in one undo step; remove one. False, nothing
        // written, when a path is empty or begins "spec." (the one spelling is set_fields': "engine.bore"), or a
        // confidence is not in confidences() (a tool's write is checked; a file's
        // entry is kept as written); removeSource false when there was none.
        bool setSource(std::string_view path, const FieldSource& s);
        bool setSources(const std::vector<std::pair<std::string, FieldSource>>& many);
        bool removeSource(std::string_view path);
        // What the file's entries say that the list does not know (an entry not an object, no "source", a confidence
        // outside the list): one line, empty when none. Not a load warning: shown once where the file is opened.
        std::string sourceNotes() const;
        // The object as save writes it (its JSON, compact; "" when there are none): for a file's clean mark.
        std::string sourcesText() const;

        // ---- comparing ------------------------------------------------------------------------------------------
        struct Difference
        {
            std::string path;
            std::vector<double> a, b;
        };
        // The Spec fields whose values differ, in declaration order (the two builds must be of one program).
        static std::vector<Difference> diff(const Build& a, const Build& b);
        // A hash of the Spec's values (not the name or the notes): the dyno's cache's key.
        // Worked out once after each change and kept: the interface asks for it many times a frame (its documents' revision
        // is this), and it prints every value of the Spec. Any thread may ask a Build nobody is changing.
        std::uint64_t hash() const;

        // ---- the simulator --------------------------------------------------------------------------------------
        // Sends every value to `host` now and each change after (nullptr: none). The host must be of these Fields.
        void attach(SimHost* host);
        // Sends what the host refused (its queue was full). True when nothing is left waiting. Call it each frame.
        bool flush();
        // The program was reloaded: these Fields are its new ones. Each value is kept by path where its type is
        // the same, else the field starts at its default; everything is sent again. The undo and redo steps are kept
        // when the new Fields have the same fields in the same order (a quality change), else dropped.
        void rebind(const Fields& fields);

        // The cells of the knock-limit table (ecu.maps.knockLimit) that still knocked when it was baked, after the bake's
        // corrections: [speed][load] on its grid. Kept with the table, not a value of the build (not in hash(), no undo
        // step): told by whoever applies a bake (`cells` are of the table the build has now), written in the file beside
        // it ("stillKnocking", docs/formats.md) and read back, and said only while the build has that very table in use,
        // whichever way it came back to it. Empty: none knocked, or nobody has said (a table baked before files did).
        void rememberKnocking(const std::vector<std::vector<bool>>& cells);
        std::vector<std::vector<bool>> stillKnocking() const;

        // The bytes of a field as the simulator lays it out (the field's size).
        std::vector<unsigned char> bytes(int field) const;

    private:
        // What a whole build has beside its values and sources, held by the step that replaced it: the other side's,
        // swapped with the build's own at each undo and redo of it.
        struct Paper
        {
            std::string name, notes;
            std::map<std::string, std::string> unknown;
            std::uint64_t document = 0;
            std::vector<LoadNote> loadNotes;
        };
        struct Change
        {
            int field;                                       // -1: a source's change alone
            std::vector<double> before, after;
            std::string sourcePath;                          // "" when no source moved
            std::optional<std::string> sourceBefore, sourceAfter;   // the entry's JSON; nullopt: none
            bool sourceByEdit = false;                       // an edit of the field removed it, nobody wrote it since
            std::vector<Paper> paper;                        // one, in a whole load's step (a vector: small when empty)
            std::vector<std::vector<LoadNote>> loadNotes;    // one, in a part's load: the list on the other side of it
            std::vector<std::uint64_t> spent;                // the ids of the load's lines this edit spent
        };

        // A knock-limit table as it is used (its axes and cells, its key), and those of its cells that still knock
        struct Knocking
        {
            std::vector<double> table;
            std::vector<std::vector<bool>> cells;
        };
        std::vector<double> knockTable() const;   // empty: no such table, or it is set aside

        void defaults();
        std::vector<double> defaultsOf(const FieldInfo& f) const;
        void change(int field, std::vector<double> after);
        // A source's entry set (or removed: nullopt), journaled as change() journals a value
        void changeSource(const std::string& path, std::optional<std::string> after);
        void putSource(const std::string& path, const std::optional<std::string>& entry);
        // The journal's own moves: changes taken back in reverse (values sent); the redo stack dropped by an edit (held
        // aside the first time in a gesture, for abandonGesture); and that hold put back or let go.
        void revert(std::vector<Change>& step);
        // The build is another document from here on (in an open gesture): the one it was, kept in the gesture.
        void nextDocument();
        void swapPaper(Paper& other) noexcept;
        void addNote(LoadNote note);
        void replaceNotes(std::vector<LoadNote> next);   // journaled (a part's load, in its gesture)
        void setSpent(const std::vector<std::uint64_t>& ids, bool spent) noexcept;
        // Takes out of the open gesture what ended where it began (endGesture's); a source an edit removed is put back.
        void dropUnchanged();
        // a level begun with its number (0: a bare one, beginGesture's; GestureScope's its own), and the innermost ended
        void beginLevel(std::uint64_t number);
        void endLevel();
        void dropRedo();
        void restoreRedo();
        void forgetEnded();
        void send(int field);
        void clampValues(const FieldInfo& f, std::vector<double>& v) const;

        // hash()'s answer for values_ as they stand; 0: to be worked out. Every line that writes values_ forgets it.
        class KeptHash
        {
        public:
            KeptHash() = default;
            KeptHash(const KeptHash& o) noexcept : hash_(o.get()) {}
            KeptHash& operator=(const KeptHash& o) noexcept { keep(o.get()); return *this; }
            std::uint64_t get() const noexcept { return hash_.load(std::memory_order_relaxed); }
            void keep(std::uint64_t h) const noexcept { hash_.store(h, std::memory_order_relaxed); }
            void forget() noexcept { keep(0); }

        private:
            mutable std::atomic<std::uint64_t> hash_{0};   // (two threads that both work it out store the same)
        };

        const Fields* fields_;
        std::vector<std::vector<double>> values_;   // a Spec field's, by its index in Fields::all(); empty otherwise
        KeptHash keptHash_;
        std::map<std::string, std::string> unknown_;
        std::map<std::string, std::string> sources_;   // a field's path without "spec." -> its entry's JSON, as written
        std::vector<std::vector<Change>> undo_, redo_;
        std::vector<std::uint64_t> undoIds_, redoIds_;   // each step's id, beside it
        std::uint64_t nextStep_ = 1;
        std::uint64_t document_ = 1, nextDocument_ = 2;
        std::vector<LoadNote> notes_;
        std::uint64_t loads_ = 0, nextNote_ = 1;
        // One a table, the last told of at the end: the last so many tables, whichever builds they were of (a bake whose table
        // is one of them already moves it to the end and is no more). A build brought back by undo over a table older than
        // that says nothing of its cells, as one whose file never did.
        static constexpr std::size_t kKnockingKept = 32;
        std::vector<Knocking> knocking_;
        std::vector<Change> gesture_;
        int gestureDepth_ = 0;
        std::vector<std::uint64_t> gestureLevels_;   // each open level's number, the outermost first: 0 a bare one
        std::uint64_t nextLevel_ = 1;
        friend class ::tee::GestureScope;
        // abandonGesture's: the redo stack the open (or just-ended) gesture dropped, and the step that gesture made
        std::vector<std::vector<Change>> heldRedo_;
        std::vector<std::uint64_t> heldRedoIds_;
        bool redoHeld_ = false;
        std::uint64_t endedStep_ = 0;   // 0: no gesture just ended (or it made no step)
        SimHost* host_ = nullptr;
        std::set<int> waiting_;
    };

    // The builds a person can pick: content/builds/ and the user's own folder.
    struct PresetEntry
    {
        std::string name;                  // the file's name without .json
        std::filesystem::path file;
        bool user = false;                 // the user's own (else shipped)
    };

    class Presets
    {
    public:
        // Every .json under each directory (shipped first, then the user's), sorted by name within each.
        static std::vector<PresetEntry> list(const std::filesystem::path& shipped, const std::filesystem::path& user);
        // The user's folder: TEE_USER_DIR, else the platform's (~/Library/Application Support/TheEngineEngine/builds,
        // %APPDATA%\TheEngineEngine\builds, $XDG_DATA_HOME or ~/.local/share/TheEngineEngine/builds).
        static std::filesystem::path userDirectory();
    };
} // namespace tee
