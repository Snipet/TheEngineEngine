// app/GarageLibrary.cpp: GarageLibrary.h.
#include "GarageLibrary.h"

#if defined(TEE_HAS_UI_FRAME)

#include "app/host/HostSources.h"

#include "tee/Build.h"
#include "tee/Predict.h"
#include "tee/Fields.h"

#include <algorithm>
#include <system_error>

namespace tee::app
{
    namespace fs = std::filesystem;
    using ui::garage::Part;

    namespace
    {
        Part toPart(BuildPart p)
        {
            return p == BuildPart::Engine ? Part::engine : p == BuildPart::Car ? Part::car : p == BuildPart::Tune ? Part::tune : Part::whole;
        }

        BuildPart fromPart(Part p)
        {
            return p == Part::engine ? BuildPart::Engine : p == Part::car ? BuildPart::Car : p == Part::tune ? BuildPart::Tune : BuildPart::Whole;
        }

        bool samePath(const fs::path& a, const fs::path& b)
        {
            if (a.empty() || b.empty())
                return false;
            std::error_code ec;
            return fs::equivalent(a, b, ec) || a.lexically_normal() == b.lexically_normal();
        }

        // A name as a file's: the characters a file system refuses become '-'.
        std::string fileName(std::string name)
        {
            if (!files::isUtf8(name))
                return "Untitled";   // (a name that is not text names no file: files::pathOf)
            for (char& c : name)
                if (c == '/' || c == '\\' || c == ':' || c == '*' || c == '?' || c == '"' || c == '<' || c == '>' || c == '|'
                    || static_cast<unsigned char>(c) < 32)
                    c = '-';
            while (!name.empty() && (name.back() == ' ' || name.back() == '.'))
                name.pop_back();
            while (!name.empty() && (name.front() == ' ' || name.front() == '.'))
                name.erase(name.begin());
            return name.empty() ? std::string("Untitled") : name;
        }

        constexpr double kRescanSeconds = 3.0;
    }

    GarageLibrary::GarageLibrary(files::BuildFile& document, std::shared_ptr<Sim> sim, fs::path shipped, fs::path user)
        : document_(document), sim_(std::move(sim)), shipped_(std::move(shipped)), user_(std::move(user))
    {
        rescan();
    }

    GarageLibrary::GarageLibrary(files::BuildFile& document, std::function<std::shared_ptr<Sim>()> sim, fs::path shipped,
                                 fs::path user)
        : GarageLibrary(document, std::shared_ptr<Sim>(), std::move(shipped), std::move(user))
    {
        simLater_ = std::move(sim);
    }

    GarageLibrary::~GarageLibrary()
    {
        predict_.reset();   // its workers joined here, before the program they hold a share of is let go
    }

    GarageLibrary::Listing GarageLibrary::list()
    {
        Listing out;
        // The program's Spec, field by field: each program has a generation of its own, also the one compiled from what the
        // preview read and a QUALITY change's, whose fields are the same and read every file the same.
        if (const Fields& fields = document_.build().fields(); fieldsText_.empty() || fields.generation() != fieldsSeen_)
        {
            fieldsSeen_ = fields.generation();
            fieldsText_.clear();
            for (const FieldInfo& f : fields.all())
            {
                if (f.block != "spec")
                    continue;
                fieldsText_ += f.path + '|' + f.type + '|' + std::to_string(f.section) + '|' + std::to_string(f.fallback());
                if (f.hasRange())
                    fieldsText_ += '|' + std::to_string(*f.minimum) + '|' + std::to_string(*f.maximum);
                for (const std::string& c : f.choices)
                    fieldsText_ += '|' + c;
                fieldsText_ += f.hidden ? "|hidden\n" : "\n";
            }
        }
        out.fields = fieldsText_;
        const auto look = [&out](const fs::path& dir, bool user) {
            std::error_code ec;
            if (dir.empty() || !fs::is_directory(dir, ec))
                return;
            const std::size_t first = out.files.size();
            for (auto it = fs::recursive_directory_iterator(dir, ec); !ec && it != fs::recursive_directory_iterator();
                 it.increment(ec))
            {
                if (!user && it.depth() == 0 && it->is_directory(ec)
                    && files::BuildLibrary::isFixture(it->path().lexically_relative(dir)))
                {
                    it.disable_recursion_pending();   // the test suite's fixtures: not shipped builds
                    continue;
                }
                if (it->is_regular_file(ec) && it->path().extension() == ".json")
                {
                    // (the directory's own entry: on Windows it holds both, and the file is not opened)
                    Listed f{ it->path(), user, 0, {} };
                    std::error_code none;
                    f.size = it->file_size(none);
                    f.written = it->last_write_time(none);
                    out.files.push_back(std::move(f));
                }
            }
            std::sort(out.files.begin() + static_cast<std::ptrdiff_t>(first), out.files.end(),
                      [](const Listed& a, const Listed& b) { return a.path < b.path; });
        };
        look(shipped_, false);
        look(user_, true);
        return out;
    }

    void GarageLibrary::rescan()
    {
        read(list());
    }

    void GarageLibrary::rescanIfChanged()
    {
        sinceScan_ = 0.0;
        if (Listing now = list(); now != listed_)
            read(std::move(now));
        else if (!unread_.empty())
        {
            // the files that would not open when they were read, tried again, and no other
            std::vector<Listed> still;
            bool came = false;
            for (const Listed& listed : unread_)
            {
                Entry e;
                const Reading got = readFile(listed, e);
                if (got == Reading::held)
                    still.push_back(listed);
                else if (got == Reading::build)
                {
                    // in the listing's order: the shipped ones first, each folder's by path
                    const auto at = std::upper_bound(entries_.begin(), entries_.end(), e, [](const Entry& a, const Entry& b) {
                        return a.user != b.user ? !a.user : a.file < b.file;
                    });
                    entries_.insert(at, std::move(e));
                    came = true;
                }
            }
            unread_ = std::move(still);
            if (came)
                summarise();
        }
    }

    GarageLibrary::Reading GarageLibrary::readFile(const Listed& listed, Entry& e)
    {
        const fs::path& f = listed.path;
        std::string name;
        if (!files::nameText(f, name))   // not offered: it would open by no name a card could show
        {
            files::notTextOnce(f.parent_path());
            return Reading::none;
        }
        // (read once for both below: a file held between two readings would be a card with no values)
        std::string text, error;
        if (!readText(f, text))
            return Reading::held;
        const Fields& fields = document_.build().fields();
        if (!files::contentsOf(text, f, fields, e.contents, error))
            return Reading::none;
        e.file = f;
        e.user = listed.user;
        // its values, read once a scan (a summary made again on every edit of the document reuses them)
        tee::Build scratch(fields);
        std::vector<std::string> warnings;
        if (scratch.load(text, BuildPart::Whole, warnings, error))
        {
            for (const int i : e.contents.fields)
                e.values.push_back({ fields.all()[static_cast<std::size_t>(i)].path.substr(5), scratch.values(i) });
            if (e.contents.part == BuildPart::Whole)
                e.hash = scratch.hash();
        }
        return Reading::build;
    }

    void GarageLibrary::read(Listing listing)
    {
        sinceScan_ = 0.0;
        ++reads_;
        listed_ = std::move(listing);       // (listed before the files are read: one written meanwhile is read again)
        unread_.clear();
        std::vector<Entry> found;
        for (const Listed& listed : listed_.files)
        {
            Entry e;
            const Reading got = readFile(listed, e);
            if (got == Reading::build)
                found.push_back(std::move(e));
            else if (got == Reading::held)
                unread_.push_back(listed);
        }
        entries_ = std::move(found);
        summarise();
    }

    void GarageLibrary::summarise()
    {
        const tee::Build& doc = document_.build();
        const Fields& fields = doc.fields();
        docHash_ = doc.hash();
        docFile_ = document_.file();
        docDirty_ = document_.dirty();
        docName_ = doc.name;
        docNotes_ = doc.notes;
        currentSeen_ = current_.revision ? current_.revision() : 0;
        builds_.clear();
        for (const Entry& e : entries_)
        {
            ui::garage::BuildSummary b;
            b.id = files::utf8(e.file);   // UTF-8 on every system (files::utf8: never the ANSI code page)
            b.name = e.contents.name.empty() ? files::utf8(e.file.stem()) : e.contents.name;
            b.notes = e.contents.notes;
            b.part = toPart(e.contents.part);
            b.user = e.user;
            b.current = e.contents.part == BuildPart::Whole && samePath(e.file, docFile_);
            if (b.current)
            {
                // the document's values as they stand: every Spec field a person sets (the document holds them all,
                // whatever the file named)
                b.name = doc.name.empty() ? b.name : doc.name;
                b.notes = doc.notes;
                for (std::size_t i = 0; i < fields.all().size(); ++i)
                {
                    const FieldInfo& f = fields.all()[i];
                    if (f.block == "spec" && f.section >= 0 && !f.hidden && f.kind != FieldKind::Rev)
                        b.values.push_back({ f.path.substr(5), doc.values(static_cast<int>(i)) });
                }
                if (current_.curve)
                {
                    if (const ui::DynoTrace* t = current_.curve(docHash_); t != nullptr)
                        b.curve = *t;
                }
                else if (const auto it = curves_.find(docHash_); it != curves_.end())
                    b.curve = it->second;
            }
            else
            {
                b.values = e.values;
                if (const auto it = curves_.find(e.hash); e.hash != 0 && it != curves_.end())
                    b.curve = it->second;
            }
            builds_.push_back(std::move(b));
        }
        ++revision_;
    }

    void GarageLibrary::setCurrent(Current current)
    {
        current_ = std::move(current);
        summarise();
    }

    void GarageLibrary::prefer(const std::string& id)
    {
        preferred_ = id;
        // the chosen card's curve at once: the one being made for another card is given up (asked again later; the
        // service's next request cancels it)
        if (const Entry* e = find(id); e != nullptr && asking_ && e->hash != 0 && e->hash != askedFor_
                                         && curves_.count(e->hash) == 0 && !(current_.curve && e->hash == docHash_))
            asking_ = false;
    }

    void GarageLibrary::wanted(const std::vector<std::string>& inView)
    {
        inView_ = inView;
        wantedAt_ = ticks_;
        everWanted_ = true;
    }

    void GarageLibrary::takeProgram()
    {
        // the program asked for each tick: the playing program's full-rate one (app/Offline.cpp), the same across a
        // QUALITY change; a compile of sim/ played anew is another program, and its curves are all made again. Not
        // until GARAGE has been shown: its program (at ECONOMY a full-rate compile) is paid for on first need.
        if (!simLater_ || !everWanted_)
            return;
        std::shared_ptr<Sim> now = simLater_();
        if (!now || now == sim_)
            return;
        predict_.reset();
        sim_ = std::move(now);
        curves_.clear();
        asking_ = false;
        askedFor_ = 0;
        curveError_.clear();
        summarise();
    }

    const PredictOptions* GarageLibrary::cardOptions() const noexcept
    {
        return predict_ ? &predict_->options() : nullptr;
    }

    PredictOptions GarageLibrary::curveOptions()
    {
        PredictOptions options;
        options.threads = 1;    // the same curve whatever the threads (Predict.h), less of the machine
        return options;
    }

    void GarageLibrary::askNextCurve()
    {
        if (!sim_ || asking_ || !curveError_.empty())
            return;
        // only while GARAGE is shown (it says so each frame: wanted); a request in flight finishes, no new one starts
        if (!everWanted_ || ticks_ > wantedAt_ + 2)
            return;
        // DYNO's own prediction first (the owner's edit): the library's waits while it runs
        if (current_.busy && current_.busy())
            return;
        // the chosen card's first, then those in view, then the rest in the library's order
        std::vector<const Entry*> order;
        if (const Entry* chosen = find(preferred_); chosen != nullptr)
            order.push_back(chosen);
        for (const std::string& id : inView_)
            if (const Entry* e = find(id); e != nullptr)
                order.push_back(e);
        for (const Entry& e : entries_)
            order.push_back(&e);
        for (const Entry* ep : order)
        {
            const Entry& e = *ep;
            // the current build's is DYNO's (setCurrent), while the document is the file as it stands
            if (e.hash == 0 || curves_.count(e.hash) != 0 || (current_.curve && e.hash == docHash_))
                continue;
            if (!predict_)
            {
                predict_ = std::make_unique<PredictService>(sim_, curveOptions());
            }
            tee::Build scratch(document_.build().fields());
            std::vector<std::string> warnings;
            std::string error;
            if (!scratch.loadFile(e.file, BuildPart::Whole, warnings, error))
                continue;
            // written since its card was read: its curve would be kept under the values the card still has, which another
            // file may hold (docs/handoffs/fp-stamps.md, row 8). The next look at the folder reads it, and it is asked then.
            if (scratch.hash() != e.hash)
                continue;
            askedFor_ = e.hash;
            asked_ = predict_->request(scratch);
            ++curvesAsked_;
            lastAsked_ = files::utf8(e.file);   // (a card's id, as entries give it)
            asking_ = true;
            return;
        }
    }

    void GarageLibrary::tick(float dt)
    {
        ++ticks_;
        takeProgram();
        sinceScan_ += std::max(0.0f, dt);
        if (sinceScan_ >= kRescanSeconds)
            rescanIfChanged();
        if (document_.build().hash() != docHash_ || document_.file() != docFile_ || document_.dirty() != docDirty_
            || document_.build().name != docName_ || document_.build().notes != docNotes_)
            summarise();
        else if (current_.revision && current_.revision() != currentSeen_)
            summarise();   // DYNO's curve for the current build moved
        if (predict_ && asking_)
        {
            PredictCurve curve;
            while (predict_->take(curve))
                if (curve.request == asked_ && curve.refined)
                {
                    asking_ = false;
                    curves_[askedFor_] = ui::ServiceDyno::traceOf(curve, "predicted");
                    summarise();
                }
            if (asking_ && !predict_->busy() && !predict_->error().empty())
            {
                asking_ = false;
                curveError_ = predict_->error();     // the program cannot be predicted: no more asking
                ++revision_;
            }
        }
        askNextCurve();
    }

    const GarageLibrary::Entry* GarageLibrary::find(const std::string& id) const
    {
        for (const Entry& e : entries_)
            if (files::utf8(e.file) == id)
                return &e;
        return nullptr;
    }

    bool GarageLibrary::load(const std::string& id, Part part, std::string& error)
    {
        const Entry* e = find(id);
        if (e == nullptr)
        {
            error = "no build " + id;
            return false;
        }
        std::vector<std::string> warnings;
        bool ok = false;
        if (part == Part::whole)
        {
            if (e->contents.part != BuildPart::Whole)
            {
                error = "the file holds the " + std::string(partName(e->contents.part)) + " alone: load it as that part";
                return false;
            }
            ok = document_.open(e->file, BuildPart::Whole, warnings, error);
        }
        else if (e->contents.declared)
            ok = document_.open(e->file, fromPart(part), warnings, error);
        else
        {
            ok = files::applyFields(document_.build(), e->file, e->contents, fromPart(part), warnings, error);
            if (ok)
                document_.recent().add(e->file);
        }
        summarise();
        return ok;
    }

    bool GarageLibrary::save(std::string& error)
    {
        const fs::path& file = document_.file();
        if (file.empty())
        {
            error = "the build has no file yet: save it as a name";
            return false;
        }
        const Entry* e = find(files::utf8(file));
        if (e != nullptr && !e->user)
        {
            error = "a shipped build is not written over: save it as a name of your own";
            return false;
        }
        const bool ok = document_.save(error);
        rescan();
        return ok;
    }

    fs::path GarageLibrary::fileOf(const std::string& name) const
    {
        return user_ / files::pathOf(fileName(name) + ".json");
    }

    std::string GarageLibrary::wouldLose(const std::string& name) const
    {
        if (!words_.cut || (!name.empty() && user_.empty()))
            return {};
        return words_.cut(document_.cutIn(name.empty() ? document_.file() : fileOf(name)));
    }

    bool GarageLibrary::saveAs(const std::string& name, std::string& error)
    {
        if (user_.empty())
        {
            error = "there is no folder for your builds";
            return false;
        }
        const std::string was = document_.build().name;
        document_.build().name = name;
        const bool ok = document_.saveAs(fileOf(name), BuildPart::Whole, error);
        if (!ok)
            document_.build().name = was;
        rescan();
        return ok;
    }

    bool GarageLibrary::duplicate(const std::string& id, std::string& newId, std::string& error)
    {
        const Entry* e = find(id);
        if (e == nullptr)
        {
            error = "no build " + id;
            return false;
        }
        const std::string base = (e->contents.name.empty() ? files::utf8(e->file.stem()) : e->contents.name) + " copy";
        std::string name = base;
        std::error_code ec;
        for (int n = 2; fs::exists(user_ / files::pathOf(fileName(name) + ".json"), ec); ++n)
            name = base + " " + std::to_string(n);
        const fs::path to = user_ / files::pathOf(fileName(name) + ".json");
        if (!files::copyBuild(e->file, to, name, error))
            return false;
        newId = files::utf8(to);
        rescan();
        return true;
    }

    bool GarageLibrary::remove(const std::string& id, std::string& error)
    {
        const Entry* e = find(id);
        if (e == nullptr)
        {
            error = "no build " + id;
            return false;
        }
        if (!e->user)
        {
            error = "a shipped build cannot be deleted";
            return false;
        }
        std::error_code ec;
        if (!fs::remove(e->file, ec))
        {
            error = "cannot delete " + files::utf8(e->file) + (ec ? ": " + ec.message() : std::string());
            return false;
        }
        document_.recent().remove(e->file);
        rescan();
        return true;
    }

    bool GarageLibrary::revert(std::string& error)
    {
        if (document_.file().empty())
        {
            error = "the build has no file to go back to";
            return false;
        }
        std::vector<std::string> warnings;
        const fs::path file = document_.file();
        const bool ok = document_.open(file, BuildPart::Whole, warnings, error);
        summarise();
        return ok;
    }

    bool GarageLibrary::unsaved() const
    {
        return document_.dirty();
    }

    std::string GarageLibrary::notes() const
    {
        return document_.build().notes;
    }

    void GarageLibrary::setNotes(const std::string& text)
    {
        document_.build().notes = text;
        summarise();
    }
}

#endif
