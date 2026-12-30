// shell/files/BuildFiles.cpp: BuildFiles.h.
#include "files/BuildFiles.h"

#include "tee/Fields.h"

#include <nlohmann/json.hpp>

#include <algorithm>
#include <cstdio>
#include <fstream>
#include <map>
#include <sstream>
#include <system_error>

namespace tee::files
{
    // ---- UTF-8 names (BuildFiles.h) -----------------------------------------------------------------------------
    bool isUtf8(const std::string& text)
    {
        const auto* b = reinterpret_cast<const unsigned char*>(text.data());
        const std::size_t n = text.size();
        for (std::size_t i = 0; i < n;)
        {
            const unsigned char c = b[i];
            if (c < 0x80)
            {
                ++i;
                continue;
            }
            std::size_t len = 0;
            std::uint32_t cp = 0, least = 0;
            if ((c & 0xE0) == 0xC0)
            {
                len = 2;
                cp = c & 0x1F;
                least = 0x80;
            }
            else if ((c & 0xF0) == 0xE0)
            {
                len = 3;
                cp = c & 0x0F;
                least = 0x800;
            }
            else if ((c & 0xF8) == 0xF0)
            {
                len = 4;
                cp = c & 0x07;
                least = 0x10000;
            }
            else
                return false;
            if (i + len > n)
                return false;
            for (std::size_t k = 1; k < len; ++k)
            {
                if ((b[i + k] & 0xC0) != 0x80)
                    return false;
                cp = (cp << 6) | (b[i + k] & 0x3F);
            }
            if (cp < least || cp > 0x10FFFF || (cp >= 0xD800 && cp <= 0xDFFF))
                return false;
            i += len;
        }
        return true;
    }

    namespace
    {
        void put(std::string& out, std::uint32_t cp)
        {
            if (cp < 0x80)
                out += static_cast<char>(cp);
            else if (cp < 0x800)
            {
                out += static_cast<char>(0xC0 | (cp >> 6));
                out += static_cast<char>(0x80 | (cp & 0x3F));
            }
            else if (cp < 0x10000)
            {
                out += static_cast<char>(0xE0 | (cp >> 12));
                out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
                out += static_cast<char>(0x80 | (cp & 0x3F));
            }
            else
            {
                out += static_cast<char>(0xF0 | (cp >> 18));
                out += static_cast<char>(0x80 | ((cp >> 12) & 0x3F));
                out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
                out += static_cast<char>(0x80 | (cp & 0x3F));
            }
        }
        constexpr std::uint32_t kReplacement = 0xFFFD;
    }

    bool utf16ToUtf8(std::u16string_view in, std::string& out)
    {
        out.clear();
        bool text = true;
        for (std::size_t i = 0; i < in.size(); ++i)
        {
            const std::uint32_t u = in[i];
            if (u >= 0xD800 && u <= 0xDBFF && i + 1 < in.size() && in[i + 1] >= 0xDC00 && in[i + 1] <= 0xDFFF)
            {
                put(out, 0x10000 + ((u - 0xD800) << 10) + (static_cast<std::uint32_t>(in[i + 1]) - 0xDC00));
                ++i;
            }
            else if (u >= 0xD800 && u <= 0xDFFF)   // a surrogate alone
            {
                put(out, kReplacement);
                text = false;
            }
            else
                put(out, u);
        }
        return text;
    }

    bool bytesToUtf8(std::string_view in, std::string& out)
    {
        out.clear();
        bool text = true;
        for (std::size_t i = 0; i < in.size();)
        {
            // the longest well-formed sequence here, else one byte replaced
            std::size_t len = 1;
            const auto c = static_cast<unsigned char>(in[i]);
            if (c >= 0x80)
                len = (c & 0xE0) == 0xC0 ? 2 : (c & 0xF0) == 0xE0 ? 3 : (c & 0xF8) == 0xF0 ? 4 : 0;
            if (len == 1)
            {
                out += in[i++];
                continue;
            }
            if (len != 0 && i + len <= in.size() && isUtf8(std::string(in.substr(i, len))))
            {
                out.append(in.substr(i, len));
                i += len;
                continue;
            }
            put(out, kReplacement);
            text = false;
            ++i;
        }
        return text;
    }

    bool nameText(const fs::path& p, std::string& out, bool generic)
    {
#ifdef _WIN32
        // Windows' own name is UTF-16: converted by hand (path::u8string() throws on a lone surrogate)
        std::wstring w = p.native();
        if (generic)
            std::replace(w.begin(), w.end(), L'\\', L'/');
        const bool text = utf16ToUtf8(std::u16string_view(reinterpret_cast<const char16_t*>(w.data()), w.size()), out);
#else
        // a name is bytes here
        const bool text = bytesToUtf8(generic ? p.generic_string() : p.native(), out);
#endif
        if (!text)
            out.clear();
        return text;
    }

    std::string utf8(const fs::path& p)
    {
        std::string out;
        return nameText(p, out) ? out : std::string(kNotText);
    }

    std::string utf8OrEmpty(const fs::path& p)
    {
        std::string out;
        return nameText(p, out) ? out : std::string();
    }

    std::string utf8Generic(const fs::path& p)
    {
        std::string out;
        return nameText(p, out, true) ? out : std::string(kNotText);
    }

    fs::path pathOf(const std::string& utf8)
    {
        if (!isUtf8(utf8))
            return fs::path();
        try
        {
            return fs::path(std::u8string(utf8.begin(), utf8.end()));
        }
        catch (...)
        {
            return fs::path();
        }
    }

    // ---- RecentFiles --------------------------------------------------------------------------------------------
    namespace
    {
        bool samePath(const fs::path& a, const fs::path& b)
        {
            std::error_code ec;
            if (fs::exists(a, ec) && fs::exists(b, ec))
                return fs::equivalent(a, b, ec);
            return a.lexically_normal() == b.lexically_normal();
        }
    }

    void RecentFiles::add(const fs::path& file)
    {
        if (file.empty())
            return;
        remove(file);
        files_.insert(files_.begin(), file);
        if (files_.size() > kMost)
            files_.resize(kMost);
    }

    void RecentFiles::remove(const fs::path& file)
    {
        files_.erase(std::remove_if(files_.begin(), files_.end(), [&](const fs::path& f) { return samePath(f, file); }),
                     files_.end());
    }

    void RecentFiles::prune()
    {
        std::error_code ec;
        files_.erase(std::remove_if(files_.begin(), files_.end(),
                                    [&](const fs::path& f) { return !fs::is_regular_file(f, ec); }),
                     files_.end());
    }

    std::vector<std::string> RecentFiles::save() const
    {
        std::vector<std::string> out;
        for (const fs::path& f : files_)
            if (std::string text; nameText(f, text))   // (a name that is not text is not kept: it names no file again)
                out.push_back(std::move(text));
        return out;
    }

    void RecentFiles::load(const std::vector<std::string>& files)
    {
        files_.clear();
        for (auto it = files.rbegin(); it != files.rend(); ++it)
            add(pathOf(*it));
    }

    // ---- BuildFile ----------------------------------------------------------------------------------------------
    BuildFile::BuildFile(tee::Build& build) : build_(build)
    {
        last_ = build_.document();
        papers_[last_] = { {}, now(), false, last_ };
    }

    BuildFile::Paper& BuildFile::here() const
    {
        const std::uint64_t document = build_.document();
        const auto at = papers_.find(document);
        if (at == papers_.end())
        {
            // (a whole build loaded by someone else than open(): the file stays the last one's, and what it holds)
            Paper was = papers_[last_];
            was.asRead = false;
            last_ = document;
            return papers_[document] = was;
        }
        last_ = document;
        return at->second;
    }

    void BuildFile::wrote(std::uint64_t document, const fs::path& file, Mark holds)
    {
        Paper& mine = papers_[document];
        // A file holds one document. Another that had this one for its file (open now, or an undo away) has none any more,
        // and what it holds is nowhere on the disk: Save asks for its name. Not a reading of the same file: that is this
        // document at another time.
        for (auto& [id, other] : papers_)
            if (id != document && !other.file.empty() && samePath(other.file, file))
            {
                if (other.line != mine.line)
                    other.file.clear();
                other.clean = other.line == mine.line ? holds : Mark{};
                other.asRead = false;
            }
        mine.file = file;
        mine.asRead = false;
        mine.clean = std::move(holds);
    }

    BuildFile::Mark BuildFile::now() const
    {
        return { build_.hash(), build_.name, build_.notes, build_.sourcesText() };
    }

    bool BuildFile::dirty() const
    {
        return now() != here().clean;
    }

    void BuildFile::markClean()
    {
        here().clean = now();
    }

    void BuildFile::absorbBake(std::uint64_t before, std::uint64_t after)
    {
        // clean just before the write: the name, the notes and the fields' sources as they were too (the bake writes
        // none of them; the mark carries all four since c-sources-shell-mark)
        Mark& clean = here().clean;
        if (clean.hash == before && build_.name == clean.name && build_.notes == clean.notes
            && build_.sourcesText() == clean.sources)
            clean.hash = after;
        for (const std::weak_ptr<Seen>& held : seen_)
            if (const std::shared_ptr<Seen> s = held.lock(); s != nullptr && s->mark.hash == before)
                s->mark.hash = after;
    }

    std::shared_ptr<const BuildFile::Seen> BuildFile::see()
    {
        std::erase_if(seen_, [](const std::weak_ptr<Seen>& s) { return s.expired(); });
        const auto s = std::make_shared<Seen>();
        s->mark = now();
        seen_.push_back(s);
        return s;
    }

    namespace
    {
        // As nameFile names it: ".json" when it has no extension
        fs::path named(fs::path file)
        {
            if (!file.has_extension())
                file += ".json";
            return file;
        }
    }

    std::vector<LoadNote> BuildFile::cutIn(const fs::path& file) const
    {
        const Paper& mine = here();
        std::vector<LoadNote> out;
        if (!mine.asRead || mine.file.empty() || file.empty() || !samePath(mine.file, named(file)))
            return out;
        for (const LoadNote& n : build_.loadNotes())
            if (n.file && n.changed() && build_.stands(n))
                out.push_back(n);
        return out;
    }

    std::vector<LoadNote> BuildFile::cutIn(const Taken& taken, const fs::path& file) const
    {
        if (taken.cut.empty() || file.empty() || !samePath(taken.cutFile, named(file)))
            return {};
        const auto at = papers_.find(taken.document);
        return at != papers_.end() && at->second.asRead ? taken.cut : std::vector<LoadNote>{};
    }

    void BuildFile::makeNew()
    {
        build_.reset(BuildPart::Whole);
        build_.name.clear();
        build_.notes.clear();
        papers_[build_.document()] = { {}, now(), false, build_.document() };
    }

    bool BuildFile::open(const fs::path& file, BuildPart part, std::vector<std::string>& warnings, std::string& error)
    {
        here();
        if (!build_.loadFile(file, part, warnings, error))
            return false;
        if (part == BuildPart::Whole)
        {
            if (build_.name.empty())
                build_.name = utf8(file.stem());
            const std::uint64_t document = build_.document();
            // (a file some document here has already, the last one or one further back: that document again)
            std::uint64_t line = document;
            for (const auto& [id, had] : papers_)
                if (id != document && !had.file.empty() && samePath(had.file, file))
                    line = had.line;
            papers_[document] = { file, now(), true, line };
        }
        recent_.add(file);
        return true;
    }

    bool BuildFile::save(std::string& error)
    {
        const fs::path file = here().file;
        if (file.empty())
        {
            error = "no file yet: save it as a file first";
            return false;
        }
        return saveAs(file, BuildPart::Whole, error);
    }

    bool BuildFile::nameFile(const fs::path& given, fs::path& file, std::string& error)
    {
        if (given.empty())
        {
            error = "no file is named (a name that is not text names none)";
            return false;
        }
        file = given;
        if (!file.has_extension())
            file += ".json";
        std::error_code ec;
        if (file.has_parent_path())
            fs::create_directories(file.parent_path(), ec);
        return true;
    }

    bool BuildFile::saveAs(const fs::path& given, BuildPart part, std::string& error)
    {
        fs::path file;
        if (!nameFile(given, file, error) || !build_.saveFile(file, part, error))
            return false;
        if (part == BuildPart::Whole)
        {
            here();
            wrote(build_.document(), file, now());
        }
        recent_.add(file);
        return true;
    }

    BuildFile::Taken BuildFile::take()
    {
        Taken t;
        t.text = build_.save();
        t.seen = see();
        here();
        t.document = build_.document();
        t.cutFile = here().file;
        t.cut = cutIn(t.cutFile);
        return t;
    }

    BuildFile::Saved BuildFile::saveAs(const Taken& taken, const fs::path& given, BuildPart part, std::string& error)
    {
        const bool same = taken.document == build_.document();
        if (same && still(*taken.seen))
            return saveAs(given, part, error) ? Saved::all : Saved::no;
        tee::Build then(build_.fields());
        std::vector<std::string> warnings;   // (of its own text, read back: nothing a person wrote)
        fs::path file;
        if (!then.load(taken.text, BuildPart::Whole, warnings, error) || !nameFile(given, file, error)
            || !then.saveFile(file, part, error))
            return Saved::no;
        if (part == BuildPart::Whole)
        {
            here();
            wrote(taken.document, file, { then.hash(), then.name, then.notes, then.sourcesText() });
        }
        recent_.add(file);
        return same ? Saved::earlier : Saved::other;
    }

    std::string BuildFile::title() const
    {
        std::string t = build_.name.empty() ? (file().empty() ? std::string("Untitled") : utf8(file().stem())) : build_.name;
        return dirty() ? t + " *" : t;
    }

    // ---- the library --------------------------------------------------------------------------------------------
    namespace
    {
        // A whole build's listed name, never throwing (the lead, 21 Dec): the file's own name when it is text. One that
        // is not stays listed for the assistant (card A's X-063: shown with U+FFFD and a note, and load_build says why
        // it cannot load it): on Linux and macOS as its own bytes, which the assistant's text filter marks with U+FFFD
        // itself, exactly as before; on Windows, whose name is UTF-16 and cannot be those bytes, made by hand with
        // U+FFFD for each lone surrogate (files::utf16ToUtf8).
        std::string listedName(const fs::path& stem, bool generic)
        {
#ifdef _WIN32
            std::wstring w = stem.native();
            if (generic)
                std::replace(w.begin(), w.end(), L'\\', L'/');
            std::string out;
            utf16ToUtf8(std::u16string_view(reinterpret_cast<const char16_t*>(w.data()), w.size()), out);
            return out;
#else
            return generic ? stem.generic_string() : stem.native();
#endif
        }
    }
    // A file in a builds folder whose name is not text (files::nameText) is not offered as a build: said once on the
    // console, with its folder, for the person who wonders where it went.
    void notTextOnce(const fs::path& folder)
    {
        static bool said = false;   // (a plain flag: nothing to destroy)
        if (said)
            return;
        said = true;
        std::fprintf(stderr, "builds: a file in %s whose name is not text (UTF-8) is not listed: rename it to list it\n",
                     utf8(folder).c_str());
    }

    bool readSummary(const fs::path& file, BuildSummary& out)
    {
        std::ifstream in(file, std::ios::binary);
        if (!in)
            return false;
        std::stringstream text;
        text << in.rdbuf();
        const nlohmann::json j = nlohmann::json::parse(text.str(), nullptr, /*allow_exceptions*/ false);
        if (!j.is_object() || j.value("format", std::string()) != "tee-build")
            return false;
        out.file = file;
        out.name = listedName(file.stem(), false);   // never thrown over (its use decides whether to offer it)
        out.title = j.value("name", std::string());
        out.notes = j.value("notes", std::string());
        out.part = j.value("part", std::string());
        if (const auto spec = j.find("spec"); spec != j.end() && spec->is_object())
        {
            if (const auto engine = spec->find("engine"); engine != spec->end() && engine->is_object())
            {
                if (const auto l = engine->find("layout"); l != engine->end() && l->is_string())
                    out.layout = l->get<std::string>();
                if (const auto d = engine->find("displacement"); d != engine->end() && d->is_number())
                    out.displacement = d->get<double>();
            }
            if (const auto boost = spec->find("boost"); boost != spec->end() && boost->is_object())
                if (const auto k = boost->find("kind"); k != boost->end() && k->is_string())
                    out.boost = k->get<std::string>();
        }
        std::error_code ec;
        out.modified = fs::last_write_time(file, ec);
        return true;
    }

    BuildLibrary::BuildLibrary(fs::path shipped, fs::path user) : shipped_(std::move(shipped)), user_(std::move(user)) {}

    bool BuildLibrary::validName(const std::string& name, std::string& why)
    {
        if (name.empty() || name.size() > 120)
        {
            why = "a build's name is 1 to 120 characters";
            return false;
        }
        if (!isUtf8(name))
        {
            why = "a build's name is text (UTF-8)";
            return false;
        }
        for (const char c : name)
            if (c == '/' || c == '\\' || c == ':' || c == '*' || c == '?' || c == '"' || c == '<' || c == '>' || c == '|'
                || static_cast<unsigned char>(c) < 32)
            {
                why = "a build's name may not hold / \\ : * ? \" < > | or a control character";
                return false;
            }
        if (name.front() == ' ' || name.back() == ' ' || name.front() == '.' || name.back() == '.')
        {
            why = "a build's name may not start or end with a space or a period";
            return false;
        }
        return true;
    }

    std::vector<BuildSummary> BuildLibrary::list() const
    {
        std::map<std::string, BuildSummary> shipped, user;
        const auto scan = [](const fs::path& dir, bool isUser, std::map<std::string, BuildSummary>& into) {
            std::error_code ec;
            if (dir.empty() || !fs::is_directory(dir, ec))
                return;
            for (const fs::directory_entry& e : fs::directory_iterator(dir, ec))
            {
                if (!e.is_regular_file(ec) || e.path().extension() != ".json")
                    continue;
                // a name that is not text is not offered here (GARAGE's rule: a card is opened by its id)
                if (std::string text; !nameText(e.path().stem(), text))
                {
                    notTextOnce(dir);
                    continue;
                }
                BuildSummary s;
                if (!readSummary(e.path(), s) || !s.part.empty())
                    continue;
                s.user = isUser;
                into[s.name] = std::move(s);
            }
        };
        scan(shipped_, false, shipped);
        scan(user_, true, user);
        std::vector<BuildSummary> out;
        for (auto& [name, s] : shipped)
            if (user.find(name) == user.end())
                out.push_back(std::move(s));
        for (auto& [name, s] : user)
            out.push_back(std::move(s));
        return out;
    }

    bool BuildLibrary::isFixture(const fs::path& relative)
    {
        const auto first = relative.begin();
        if (first == relative.end())
            return false;
        const std::string top = utf8(*first);
        return std::any_of(std::begin(kFixtureFolders), std::end(kFixtureFolders),
                           [&](const char* f) { return top == f; });
    }

    std::vector<WholeBuild> BuildLibrary::wholeBuilds(const Fields& fields) const
    {
        std::vector<WholeBuild> shipped, user;
        const auto whole = [&fields](const fs::path& f) {
            FileContents c;
            std::string error;
            return readContents(f, fields, c, error) && c.part == BuildPart::Whole;
        };
        std::error_code ec;
        if (!shipped_.empty() && fs::is_directory(shipped_, ec))
            for (auto it = fs::recursive_directory_iterator(shipped_, ec); !ec && it != fs::recursive_directory_iterator();
                 it.increment(ec))
            {
                const fs::path rel = it->path().lexically_relative(shipped_);
                if (it.depth() == 0 && it->is_directory(ec) && isFixture(rel))
                {
                    it.disable_recursion_pending();
                    continue;
                }
                if (!it->is_regular_file(ec) || it->path().extension() != ".json" || !whole(it->path()))
                    continue;
                fs::path stem = rel;
                stem.replace_extension();
                shipped.push_back({ listedName(stem, true), it->path(), false });
            }
        if (!user_.empty() && fs::is_directory(user_, ec))
            for (const fs::directory_entry& e : fs::directory_iterator(user_, ec))
                if (e.is_regular_file(ec) && e.path().extension() == ".json" && whole(e.path()))
                    user.push_back({ listedName(e.path().stem(), false), e.path(), true });
        const auto byName = [](const WholeBuild& a, const WholeBuild& b) { return a.name < b.name; };
        std::sort(shipped.begin(), shipped.end(), byName);
        std::sort(user.begin(), user.end(), byName);
        std::vector<WholeBuild> out;
        for (WholeBuild& b : shipped)
            if (std::none_of(user.begin(), user.end(), [&](const WholeBuild& u) { return u.name == b.name; }))
                out.push_back(std::move(b));
        for (WholeBuild& b : user)
            out.push_back(std::move(b));
        return out;
    }

    fs::path BuildLibrary::find(const std::string& name, bool& user, std::string* why) const
    {
        std::error_code ec;
        std::string reason;
        const auto fail = [&](std::string r) {
            if (why != nullptr)
                *why = std::move(r);
            return fs::path();
        };
        // a folder-qualified name: each folder a valid name, never "..", never a fixture's; the shipped folder only
        if (name.find('/') != std::string::npos)
        {
            fs::path rel;
            std::size_t at = 0;
            while (at <= name.size())
            {
                const std::size_t slash = std::min(name.find('/', at), name.size());
                const std::string part = name.substr(at, slash - at);
                if (part == ".." || !validName(part, reason))
                    return fail("'" + name + "' is not a build's name: " + (part == ".." ? std::string("no '..'") : reason));
                rel /= pathOf(part);
                at = slash + 1;
            }
            if (isFixture(rel))
                return fail("'" + name + "' is one of the test suite's fixtures, not a build to open");
            rel += ".json";
            if (!shipped_.empty() && fs::is_regular_file(shipped_ / rel, ec))
            {
                user = false;
                return shipped_ / rel;
            }
            return fail("no build named '" + name + "'");
        }
        if (!validName(name, reason))
            return fail("'" + name + "' is not a build's name: " + reason);
        if (!user_.empty() && fs::is_regular_file(user_ / pathOf(name + ".json"), ec))
        {
            user = true;
            return user_ / pathOf(name + ".json");
        }
        if (!shipped_.empty() && fs::is_regular_file(shipped_ / pathOf(name + ".json"), ec))
        {
            user = false;
            return shipped_ / pathOf(name + ".json");
        }
        return fail("no build named '" + name + "'");
    }

    bool BuildLibrary::summary(const std::string& name, BuildSummary& out) const
    {
        bool user = false;
        const fs::path f = find(name, user);
        if (f.empty() || !readSummary(f, out))
            return false;
        out.name = name;            // as it was asked for (a folder-qualified name stays one)
        out.user = user;
        return true;
    }

    bool BuildLibrary::load(BuildFile& file, const std::string& name, std::vector<std::string>& warnings,
                            std::string& error) const
    {
        bool user = false;
        const fs::path f = find(name, user, &error);
        if (f.empty())
            return false;
        // a part's file is not a build to open whole (GARAGE's rule: what it says, else what its fields hold)
        FileContents c;
        if (!readContents(f, file.build().fields(), c, error))
            return false;
        if (c.part != BuildPart::Whole)
        {
            error = "'" + name + "' holds the " + partName(c.part) + " alone (a part), not a whole build";
            return false;
        }
        return file.open(f, BuildPart::Whole, warnings, error);
    }

    bool BuildLibrary::save(BuildFile& file, const std::string& name, std::string& error) const
    {
        if (!validName(name, error))
            return false;
        if (user_.empty())
        {
            error = "there is no folder for the user's builds";
            return false;
        }
        const std::string was = file.build().name;
        file.build().name = name;
        if (!file.saveAs(user_ / pathOf(name + ".json"), BuildPart::Whole, error))
        {
            file.build().name = was;
            return false;
        }
        return true;
    }

    bool BuildLibrary::duplicate(const std::string& name, const std::string& as, std::string& error) const
    {
        if (!validName(as, error))
            return false;
        bool user = false;
        const fs::path from = find(name, user);
        if (from.empty())
        {
            error = "no build named '" + name + "'";
            return false;
        }
        const fs::path to = user_ / pathOf(as + ".json");
        std::error_code ec;
        if (fs::exists(to, ec))
        {
            error = "there is a build named '" + as + "' already";
            return false;
        }
        std::ifstream in(from, std::ios::binary);
        std::stringstream text;
        text << in.rdbuf();
        nlohmann::json j = nlohmann::json::parse(text.str(), nullptr, false);
        if (!j.is_object())
        {
            error = utf8(from) + " is not a build";
            return false;
        }
        j["name"] = as;
        fs::create_directories(user_, ec);
        std::ofstream out(to, std::ios::binary);
        out << j.dump(2) << "\n";
        if (!out)
        {
            error = "cannot write " + utf8(to);
            return false;
        }
        return true;
    }

    bool BuildLibrary::remove(const std::string& name, std::string& error) const
    {
        bool user = false;
        const fs::path f = find(name, user);
        if (f.empty())
        {
            error = "no build named '" + name + "'";
            return false;
        }
        if (!user)
        {
            error = "'" + name + "' is a shipped build: it cannot be deleted";
            return false;
        }
        std::error_code ec;
        if (!fs::remove(f, ec))
        {
            error = "cannot delete " + utf8(f) + (ec ? ": " + ec.message() : std::string());
            return false;
        }
        return true;
    }

    namespace
    {
        bool jsonOf(const std::string& text, const fs::path& file, nlohmann::json& j, std::string& error)
        {
            j = nlohmann::json::parse(text, nullptr, false);
            if (!j.is_object() || j.value("format", std::string()) != "tee-build")
            {
                error = utf8(file) + " is not a build";
                return false;
            }
            return true;
        }

        bool readJson(const fs::path& file, nlohmann::json& j, std::string& error)
        {
            std::string text;
            if (!readText(file, text))
            {
                error = "cannot read " + utf8(file);
                return false;
            }
            return jsonOf(text, file, j, error);
        }

        std::string sectionOf(const Fields& fields, const FieldInfo& f)
        {
            return f.section >= 0 ? fields.sections()[static_cast<std::size_t>(f.section)].name : std::string();
        }
    }

    bool readText(const fs::path& file, std::string& text)
    {
        text.clear();
        std::ifstream in(file, std::ios::binary);
        if (!in)
            return false;
        char part[16384];
        while (in.read(part, sizeof part) || in.gcount() > 0)
            text.append(part, static_cast<std::size_t>(in.gcount()));
        return !in.bad();       // (opened, and a part of it held by another program: Windows fails the read)
    }

    bool readContents(const fs::path& file, const Fields& fields, FileContents& out, std::string& error)
    {
        std::string text;
        if (!readText(file, text))
        {
            error = "cannot read " + utf8(file);
            return false;
        }
        return contentsOf(text, file, fields, out, error);
    }

    bool contentsOf(const std::string& text, const fs::path& file, const Fields& fields, FileContents& out, std::string& error)
    {
        nlohmann::json j;
        if (!jsonOf(text, file, j, error))
            return false;
        out = {};
        out.name = j.value("name", std::string());
        out.notes = j.value("notes", std::string());
        if (j.contains("part"))
        {
            if (!partFromName(j.value("part", std::string()), out.part))
            {
                error = utf8(file) + ": its \"part\" is none of whole, engine, car, tune";
                return false;
            }
            out.declared = true;
        }
        const auto specIt = j.find("spec");
        if (specIt == j.end() || !specIt->is_object())
            return true;
        const nlohmann::json& spec = *specIt;
        std::vector<std::string> sections;
        for (std::size_t i = 0; i < fields.all().size(); ++i)
        {
            const FieldInfo& f = fields.all()[i];
            if (f.block != "spec" || f.section < 0 || f.hidden || f.kind == FieldKind::Rev)
                continue;
            // "spec.a.b" walked through the file's objects
            const nlohmann::json* at = &spec;
            std::size_t from = 5;
            bool found = true;
            while (found && from <= f.path.size())
            {
                std::size_t dot = f.path.find('.', from);
                if (dot == std::string::npos)
                    dot = f.path.size();
                const std::string key = f.path.substr(from, dot - from);
                const auto it = at->is_object() ? at->find(key) : at->end();
                found = at->is_object() && it != at->end();
                if (found)
                    at = &*it;
                from = dot + 1;
            }
            if (!found)
                continue;
            out.fields.push_back(static_cast<int>(i));
            const std::string section = sectionOf(fields, f);
            if (std::find(sections.begin(), sections.end(), section) == sections.end())
                sections.push_back(section);
        }
        // the part: from the sections the file names (whether this program knows their fields or not)
        sections.clear();
        for (auto it = spec.begin(); it != spec.end(); ++it)
            sections.push_back(it.key());
        if (!out.declared && !sections.empty())
        {
            for (const BuildPart p : { BuildPart::Engine, BuildPart::Car, BuildPart::Tune })
                if (std::all_of(sections.begin(), sections.end(), [p](const std::string& sec) { return inPart(sec, p); }))
                {
                    out.part = p;
                    break;
                }
        }
        return true;
    }

    bool applyFields(tee::Build& build, const fs::path& file, const FileContents& contents, BuildPart part,
                     std::vector<std::string>& warnings, std::string& error)
    {
        // the file read whole into a scratch build of the same program, then the fields it names copied over
        tee::Build scratch(build.fields());
        if (!scratch.loadFile(file, BuildPart::Whole, warnings, error))
            return false;
        const Fields& fields = build.fields();
        std::vector<int> set;
        build.beginGesture();
        for (const int i : contents.fields)
        {
            const FieldInfo& f = fields.all()[static_cast<std::size_t>(i)];
            if (part != BuildPart::Whole && !inPart(sectionOf(fields, f), part))
                continue;
            build.setValues(i, scratch.values(i));
            set.push_back(i);
        }
        build.noteLoaded(set, scratch.loadNotes());
        build.endGesture();
        return true;
    }

    bool copyBuild(const fs::path& from, const fs::path& to, const std::string& newName, std::string& error)
    {
        nlohmann::json j;
        if (!readJson(from, j, error))
            return false;
        std::error_code ec;
        if (fs::exists(to, ec))
        {
            error = utf8(to) + " is there already";
            return false;
        }
        j["name"] = newName;
        if (to.has_parent_path())
            fs::create_directories(to.parent_path(), ec);
        std::ofstream out(to, std::ios::binary);
        out << j.dump(2) << "\n";
        if (!out)
        {
            error = "cannot write " + utf8(to);
            return false;
        }
        return true;
    }
}
