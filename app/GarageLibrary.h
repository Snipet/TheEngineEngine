// app/GarageLibrary.h: the GARAGE workspace's Library (ui/views/garage/Library.h, package U5) over the builds on disk
// (shell/files/BuildFiles.h), card C's tee::Build and its dyno runner:
//
//   builds()     every .json under content/builds (shipped, read only, its folders included: engines/, cars/,
//                cams/...; never the test suite's fixtures, kFixtureFolders) and the user's folder
//                (Presets::userDirectory()), shipped first, each with what its file sets (SI, by path without "spec.", the Spec's order) and its part (the file's "part", else the part
//                whose sections hold all it sets). id: the file's path. current: the file the document was last opened
//                from or saved to, whole; its values are the document's as they stand.
//   load(id, part)  a whole build: Build::loadFile, the document's file from then on. A part: the fields the file
//                sets in that part's sections, nothing else (files::applyFields), one undo step; a file that says its
//                part is read by Build::loadFile with it.
//   save, saveAs, duplicate, remove   in the user's folder only; a shipped build is never written or deleted.
//   revert       the document's file read again; unsaved: its dirty flag; notes: Build::notes.
//   curves       each whole build's predicted torque and power: the one source for a build's power (the owner's 5.1, the
//                lead's ruling, 10 Dec), the predictor with the default PredictOptions (1,000 rpm, or idle, to the
//                redline less 300; steady, warm, settled), as DYNO shows it and Claude's predict returns it. The
//                current build's is DYNO's predicted curve itself (setCurrent), the document's values as they stand;
//                every other build's is the same predictor on its file, made one at a time in the background by a
//                tee::PredictService of its own (one thread: the same curve, less of the machine), never while DYNO's
//                own prediction runs, cached by the build's hash for the program it was made on and made again when
//                the program changes (a QUALITY change, a new program); empty until made, and while the program cannot
//                be predicted (it says why: curveError()).
//
// The folders are read again every few seconds (and at once after this class writes), so a file copied in by hand
// appears. UI thread only.
#pragma once

#if defined(TEE_HAS_UI_FRAME)

#include "views/garage/Library.h"

#include "files/BuildFiles.h"

#include <cstdint>
#include <filesystem>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace tee
{
    class Sim;
    class PredictService;
    struct PredictOptions;
}

namespace tee::app
{
    class GarageLibrary final : public ui::garage::Library
    {
    public:
        // The shipped directory's folders that hold the test suite's fixtures, not builds the application ships (combo/:
        // the combination archetypes, their pack and the fuzzer's findings, builds reduced until they diverge). Never
        // listed: the owner could load one. The user's own folder is listed whole.
        // (the rule is the shell's: files::BuildLibrary::kFixtureFolders, which the assistant reads too)
        static constexpr const auto& kFixtureFolders = files::BuildLibrary::kFixtureFolders;

        // `sim` may be null (no curves), or say later what it is (a background compile): asked each tick until it has one.
        GarageLibrary(files::BuildFile& document, std::shared_ptr<Sim> sim, std::filesystem::path shipped,
                      std::filesystem::path user);
        GarageLibrary(files::BuildFile& document, std::function<std::shared_ptr<Sim>()> sim, std::filesystem::path shipped,
                      std::filesystem::path user);
        ~GarageLibrary() override;

        const std::vector<ui::garage::BuildSummary>& builds() const override { return builds_; }
        std::uint64_t revision() const override { return revision_; }
        void tick(float dt) override;
        bool load(const std::string& id, ui::garage::Part part, std::string& error) override;
        bool save(std::string& error) override;
        bool saveAs(const std::string& name, std::string& error) override;
        bool duplicate(const std::string& id, std::string& newId, std::string& error) override;
        bool remove(const std::string& id, std::string& error) override;
        bool revert(std::string& error) override;
        bool unsaved() const override;
        std::function<bool()> stillThis() override
        {
            return [&document = document_, seen = document_.see()] { return document.still(*seen); };
        }
        std::vector<std::string> loadNotes() const override
        {
            return words_.found ? words_.found() : std::vector<std::string>();
        }
        std::string wouldLose(const std::string& name) const override;
        // The words of what a load found and of what a save would lose (ui/kit/bind/host/LoadWords.h, over the frame's
        // document and units). Unset: no list, and no question.
        struct Words
        {
            std::function<std::vector<std::string>()> found;
            std::function<std::string(const std::vector<LoadNote>&)> cut;
        };
        void setWords(Words words) { words_ = std::move(words); }
        std::string notes() const override;
        void setNotes(const std::string& text) override;
        void prefer(const std::string& id) override;
        // The options each card's curve is predicted with: DYNO's predicted curve's own (PredictOptions{}: to the
        // redline less its margin, steady, warm), on one thread (the same curve whatever the threads, Predict.h).
        static PredictOptions curveOptions();
        // The options the cards' predictor was MADE with (its PredictService's own); nullptr before the first card is
        // asked for. A test reads the wiring through it, not only curveOptions()'s value (VER's mutation, 21 Dec).
        const PredictOptions* cardOptions() const noexcept;
        void wanted(const std::vector<std::string>& inView) override;
        // How many curves the library has asked its predictor for (a test's reading: it does not grow while GARAGE is
        // not shown).
        std::uint64_t curvesAsked() const noexcept { return curvesAsked_; }
        const std::string& lastAsked() const noexcept { return lastAsked_; }   // the card (its id) asked for last

        // The current build's curve, DYNO's prediction (ServiceDyno::predicted while its predictedFor is the document's
        // hash): `curve` answers for a hash (nullptr: none for it yet), `revision` moves when it changes, `busy` while
        // DYNO's own prediction runs (the library's waits for it). Unset: the current build's curve is the library's own.
        struct Current
        {
            std::function<const ui::DynoTrace*(std::uint64_t hash)> curve;
            std::function<std::uint64_t()> revision;
            std::function<bool()> busy;
        };
        void setCurrent(Current current);

        // Read the folders again now, every file.
        void rescan();
        // A file's text (files::readText; a test's stands in, for a file another program holds).
        std::function<bool(const std::filesystem::path&, std::string&)> readText = files::readText;
        // How many times the files were read (a test's reading): once, and again when a folder changed, not every few
        // seconds.
        std::uint64_t reads() const noexcept { return reads_; }
        // Why there are no curves ("" : none, or they are coming).
        const std::string& curveError() const noexcept { return curveError_; }
        // Whether a curve is being made.
        bool makingCurves() const noexcept { return asking_; }
        // The program the cards' curves are made on (the playing program's full-rate one); null until taken. A test's
        // read.
        const std::shared_ptr<Sim>& program() const noexcept { return sim_; }

    private:
        std::filesystem::path fileOf(const std::string& name) const;   // the user's file SAVE AS writes for that name
        Words words_;
        struct Entry
        {
            std::filesystem::path file;
            files::FileContents contents;
            bool user = false;
            std::uint64_t hash = 0;         // the whole build's (curves' key); 0 for a part
            std::vector<ui::garage::FieldValue> values;
        };
        // The folders as they stand: each build file's name, size and time, none of them opened. What another program
        // wrote is found by looking at this every few seconds (tick, on the interface's thread, whatever workspace is
        // shown): the files themselves are read only when it differs from the last (reading them all, some 120 ms and
        // more, every three seconds was a hitch every three seconds).
        struct Listed
        {
            std::filesystem::path path;
            bool user = false;
            std::uintmax_t size = 0;
            std::filesystem::file_time_type written{};
            bool operator==(const Listed&) const = default;
        };
        struct Listing
        {
            std::vector<Listed> files;
            std::string fields;             // what the program makes of a file (fieldsText): another's reads it otherwise
            bool operator==(const Listing&) const = default;
        };
        Listing list();
        // One file read into an entry. held: it would not open just now (a virus scan, a sync client, the program writing
        // it): kept in unread_ and tried again at each look, since its name, size and time need not move when it is let go.
        enum class Reading { build, none, held };
        Reading readFile(const Listed& listed, Entry& e);
        void read(Listing listing);
        void rescanIfChanged();
        const Entry* find(const std::string& id) const;
        void summarise();
        void askNextCurve();

        files::BuildFile& document_;
        std::shared_ptr<Sim> sim_;
        std::function<std::shared_ptr<Sim>()> simLater_;
        std::filesystem::path shipped_, user_;
        Listing listed_;                // as entries_ was read
        std::uint32_t fieldsSeen_ = 0;  // the Fields' generation fieldsText_ is of (0: none yet)
        std::string fieldsText_;
        std::vector<Listed> unread_;    // those of listed_ that would not open
        std::uint64_t reads_ = 0;
        std::vector<Entry> entries_;
        std::vector<ui::garage::BuildSummary> builds_;
        std::uint64_t revision_ = 1;
        double sinceScan_ = 0.0;
        std::uint64_t docHash_ = 0;
        std::filesystem::path docFile_;
        bool docDirty_ = false;
        std::string docName_, docNotes_;
        // the curves: for the program `sim_` (all dropped when it changes)
        void takeProgram();
        std::unique_ptr<PredictService> predict_;
        std::map<std::uint64_t, ui::DynoTrace> curves_;
        std::uint64_t askedFor_ = 0, asked_ = 0;
        bool asking_ = false;
        std::string curveError_;
        Current current_;
        std::uint64_t currentSeen_ = 0;
        std::string preferred_;           // the chosen card's id: its curve asked for first
        std::vector<std::string> inView_; // the cards in view, when GARAGE last said it was shown
        std::uint64_t ticks_ = 0, wantedAt_ = 0, curvesAsked_ = 0;
        bool everWanted_ = false;
        std::string lastAsked_;
    };
}

#endif
