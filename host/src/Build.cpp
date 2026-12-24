// host/src/Build.cpp: tee::Build and tee::Presets (Build.h).
#include "tee/Build.h"

#include "tee/SimHost.h"
#include "tee/Telemetry.h"

#include <nlohmann/json.hpp>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <sstream>

namespace tee
{
    namespace
    {
        // A file's name in words, UTF-8 with '/' between folders on every system. path::generic_string() is the
        // system's narrow encoding: on Windows the ANSI code page, which throws on a character it cannot map (a Greek
        // letter under code page 1252, a zero-width space). On Linux and macOS the two are the same bytes.
        std::string utf8Name(const std::filesystem::path& p)
        {
            const std::u8string u = p.generic_u8string();
            return std::string(u.begin(), u.end());
        }
    }

    using nlohmann::ordered_json;

    namespace
    {
        // A field's source's key: its path without "spec." ("spec.engine.bore" -> "engine.bore"), as set_fields names it
        std::string sourcePathOf(const FieldInfo& f)
        {
            return f.path.rfind("spec.", 0) == 0 ? f.path.substr(5) : f.path;
        }

        // A name of a file's own as a path holds it: a backslash before each '.', '[' and backslash in it, which split()
        // passes over and indexes() takes off, so a path always finds its name again ("a.b" -> "a\.b"). The program's
        // fields have none.
        std::string escaped(const std::string& key)
        {
            std::string out;
            for (const char c : key)
            {
                if (c == '.' || c == '[' || c == '\\')
                    out += '\\';
                out += c;
            }
            return out;
        }

        // "engine.torqueShape" -> {"engine", "torqueShape"}; "boost.turbo[1].size" -> {"boost", "turbo[1]", "size"}
        std::vector<std::string> split(std::string_view path)
        {
            std::vector<std::string> parts;
            std::string part;
            for (std::size_t i = 0; i < path.size(); ++i)
            {
                const char c = path[i];
                if (c == '\\' && i + 1 < path.size())
                {
                    part += c;
                    part += path[++i];
                }
                else if (c == '.')
                {
                    parts.push_back(part);
                    part.clear();
                }
                else
                    part += c;
            }
            parts.push_back(part);
            return parts;
        }

        // "turbo[1][2]" -> name "turbo", indexes {1, 2}
        void indexes(const std::string& token, std::string& name, std::vector<std::size_t>& out)
        {
            name.clear();
            out.clear();
            std::size_t at = 0;
            for (; at < token.size() && token[at] != '['; ++at)
            {
                if (token[at] == '\\' && at + 1 < token.size())
                    ++at;   // (escaped(): the character after it is the name's own)
                name += token[at];
            }
            while (at != std::string::npos && at < token.size())
            {
                const std::size_t e = token.find(']', at);
                out.push_back(static_cast<std::size_t>(std::strtoul(token.c_str() + at + 1, nullptr, 10)));
                at = e == std::string::npos ? e : token.find('[', e);
            }
        }

        // The JSON node at a field's place, made on the way (writing).
        ordered_json& place(ordered_json& root, const std::vector<std::string>& tokens)
        {
            ordered_json* node = &root;
            for (const std::string& token : tokens)
            {
                std::string name;
                std::vector<std::size_t> idx;
                indexes(token, name, idx);
                node = &(*node)[name];
                for (const std::size_t i : idx)
                {
                    if (!node->is_array())
                        *node = ordered_json::array();
                    while (node->size() <= i)
                        node->push_back(ordered_json::object());
                    node = &(*node)[i];
                }
            }
            return *node;
        }

        // The JSON node at a field's place, or nullptr (reading).
        const ordered_json* find(const ordered_json& root, const std::vector<std::string>& tokens)
        {
            const ordered_json* node = &root;
            for (const std::string& token : tokens)
            {
                std::string name;
                std::vector<std::size_t> idx;
                indexes(token, name, idx);
                if (!node->is_object() || !node->contains(name))
                    return nullptr;
                node = &(*node)[name];
                for (const std::size_t i : idx)
                {
                    if (!node->is_array() || node->size() <= i)
                        return nullptr;
                    node = &(*node)[i];
                }
            }
            return node;
        }

        std::uint64_t fnv1a(std::string_view text)
        {
            std::uint64_t h = 1469598103934665603ull;
            for (const char c : text)
            {
                h ^= static_cast<unsigned char>(c);
                h *= 1099511628211ull;
            }
            return h;
        }

        std::size_t leafIndex(const FieldInfo& f, std::string_view name)
        {
            std::size_t at = 0;
            for (const FieldInfo::Leaf& leaf : f.leaves)
            {
                if (leaf.name == name)
                    return at;
                at += leaf.count;
            }
            return static_cast<std::size_t>(-1);
        }

        std::size_t totalCount(const FieldInfo& f)
        {
            std::size_t n = 0;
            for (const FieldInfo::Leaf& leaf : f.leaves)
                n += leaf.count;
            return n;
        }

        // Every leaf path of a JSON object, dotted (arrays of objects as name[i]), each name escaped(); arrays of numbers
        // are leaves.
        void leavesOf(const ordered_json& node, const std::string& prefix, std::vector<std::string>& out)
        {
            if (node.is_object())
            {
                for (auto it = node.begin(); it != node.end(); ++it)
                    leavesOf(it.value(), prefix.empty() ? escaped(it.key()) : prefix + "." + escaped(it.key()), out);
                return;
            }
            if (node.is_array() && !node.empty() && node.front().is_object())
            {
                for (std::size_t i = 0; i < node.size(); ++i)
                    leavesOf(node[i], prefix + "[" + std::to_string(i) + "]", out);
                return;
            }
            out.push_back(prefix);
        }
    } // namespace

    // Whether a field is written to a build's file and read from it: every one but the hidden, which are the program's
    // or the host's working state (a section's rev, a settle's counter), except a hidden fingerprint (unit "hash":
    // spec.ecu.maps.knockLimitKey, what a baked table was made from), which belongs to the file it describes.
    bool inFile(const FieldInfo& f) noexcept
    {
        return !f.hidden || f.unit == "hash";
    }

    const char* partName(BuildPart part) noexcept
    {
        switch (part)
        {
            case BuildPart::Whole: return "whole";
            case BuildPart::Engine: return "engine";
            case BuildPart::Car: return "car";
            case BuildPart::Tune: return "tune";
        }
        return "whole";
    }

    bool partFromName(std::string_view name, BuildPart& part) noexcept
    {
        for (const BuildPart p : {BuildPart::Whole, BuildPart::Engine, BuildPart::Car, BuildPart::Tune})
            if (name == partName(p))
            {
                part = p;
                return true;
            }
        return false;
    }

    bool inPart(std::string_view section, BuildPart part) noexcept
    {
        switch (part)
        {
            case BuildPart::Whole: return true;
            case BuildPart::Engine:
                return section == "engine" || section == "valve" || section == "intake" || section == "boost"
                       || section == "exhaust" || section == "fuel";
            case BuildPart::Car: return section == "car";
            case BuildPart::Tune: return section == "ecu";
        }
        return false;
    }

    Build::Build(const Fields& fields) : fields_(&fields)
    {
        defaults();
    }

    std::vector<double> Build::defaultsOf(const FieldInfo& f) const
    {
        if (f.table())
            return std::vector<double>(totalCount(f), 0.0);
        return std::vector<double>(f.count, f.clamp(f.fallback()));
    }

    void Build::defaults()
    {
        keptHash_.forget();
        values_.assign(fields_->all().size(), {});
        for (std::size_t i = 0; i < fields_->all().size(); ++i)
        {
            const FieldInfo& f = fields_->all()[i];
            if (f.block == "spec" && f.kind != FieldKind::Rev)
                values_[i] = defaultsOf(f);
        }
    }

    int Build::fieldOf(std::string_view path) const noexcept
    {
        int i = fields_->indexOf(path);
        if (i < 0 && path.substr(0, 5) != "spec.")
            i = fields_->indexOf("spec." + std::string(path));
        if (i < 0)
            return -1;
        const FieldInfo& f = fields_->all()[static_cast<std::size_t>(i)];
        return f.block == "spec" && f.kind != FieldKind::Rev ? i : -1;
    }

    double Build::get(std::string_view path, std::size_t index) const noexcept
    {
        const int i = fieldOf(path);
        if (i < 0)
            return 0.0;
        const std::vector<double>& v = values_[static_cast<std::size_t>(i)];
        return index < v.size() ? v[index] : 0.0;
    }

    const std::vector<double>& Build::values(int field) const
    {
        static const std::vector<double> none;
        return field >= 0 && static_cast<std::size_t>(field) < values_.size() ? values_[static_cast<std::size_t>(field)]
                                                                               : none;
    }

    void Build::clampValues(const FieldInfo& f, std::vector<double>& v) const
    {
        if (!f.table())
        {
            for (double& x : v)
                x = f.clamp(x);
            return;
        }
        std::size_t at = 0;
        for (const FieldInfo::Leaf& leaf : f.leaves)
        {
            for (std::size_t k = 0; k < leaf.count && at + k < v.size(); ++k)
            {
                double& x = v[at + k];
                if (!std::isfinite(x))
                    x = 0.0;
                if (leaf.scalar == Scalar::Int)
                    x = std::clamp(std::trunc(x), 0.0, 16.0);   // a table's counts
            }
            at += leaf.count;
        }
    }

    bool Build::set(std::string_view path, double value, std::size_t index)
    {
        const int i = fieldOf(path);
        if (i < 0)
            return false;
        std::vector<double> v = values_[static_cast<std::size_t>(i)];
        if (index >= v.size())
            return false;
        v[index] = value;
        change(i, std::move(v));
        return true;
    }

    bool Build::accepts(std::string_view path, double value, std::string* why) const
    {
        const int i = fieldOf(path);
        if (i < 0)
            return false;
        const FieldInfo& f = fields_->all()[static_cast<std::size_t>(i)];
        if (!underStatedLeast(f.path, value))
            return true;
        if (why != nullptr)
        {
            char line[160];
            std::snprintf(line, sizeof line, "under the least stated bore, %.0f mm (0: derived)",
                          1000.0 * statedLeast(f.path));
            *why = line;
        }
        return false;
    }

    bool Build::setChoice(std::string_view path, std::string_view choice)
    {
        const int i = fieldOf(path);
        if (i < 0)
            return false;
        const FieldInfo& f = fields_->all()[static_cast<std::size_t>(i)];
        const int c = f.choiceIndex(choice);
        if (c < 0)
            return false;
        return set(path, f.minimum.value_or(0.0) + c);
    }

    bool Build::setValues(int field, std::vector<double> v)
    {
        if (field < 0 || static_cast<std::size_t>(field) >= values_.size() || values_[static_cast<std::size_t>(field)].empty()
            || v.size() != values_[static_cast<std::size_t>(field)].size())
            return false;
        change(field, std::move(v));
        return true;
    }

    bool Build::setValuesOutside(int field, std::vector<double> v)
    {
        if (field < 0 || static_cast<std::size_t>(field) >= values_.size() || values_[static_cast<std::size_t>(field)].empty()
            || v.size() != values_[static_cast<std::size_t>(field)].size())
            return false;
        clampValues(fields_->all()[static_cast<std::size_t>(field)], v);
        std::vector<double>& now = values_[static_cast<std::size_t>(field)];
        if (now != v)
        {
            keptHash_.forget();
            now = std::move(v);
            send(field);
        }
        return true;
    }

    bool Build::setCurve(std::string_view path, const std::vector<double>& x, const std::vector<double>& y)
    {
        const int i = fieldOf(path);
        if (i < 0)
            return false;
        const FieldInfo& f = fields_->all()[static_cast<std::size_t>(i)];
        if (f.kind != FieldKind::Curve || x.size() != y.size() || x.size() > 16)
            return false;
        std::vector<double> v(totalCount(f), 0.0);
        const std::size_t ox = leafIndex(f, "x"), oy = leafIndex(f, "y"), on = leafIndex(f, "n");
        for (std::size_t k = 0; k < x.size(); ++k)
        {
            v[ox + k] = x[k];
            v[oy + k] = y[k];
        }
        v[on] = static_cast<double>(x.size());
        change(i, std::move(v));
        return true;
    }

    bool Build::setMap(std::string_view path, const std::vector<double>& x, const std::vector<double>& y,
                       const std::vector<std::vector<double>>& z)
    {
        const int i = fieldOf(path);
        if (i < 0)
            return false;
        const FieldInfo& f = fields_->all()[static_cast<std::size_t>(i)];
        if (f.kind != FieldKind::Map || x.size() > 16 || y.size() > 16 || z.size() != x.size())
            return false;
        std::vector<double> v(totalCount(f), 0.0);
        const std::size_t ox = leafIndex(f, "x"), oy = leafIndex(f, "y"), oz = leafIndex(f, "z");
        for (std::size_t k = 0; k < x.size(); ++k)
            v[ox + k] = x[k];
        for (std::size_t k = 0; k < y.size(); ++k)
            v[oy + k] = y[k];
        for (std::size_t a = 0; a < x.size(); ++a)
        {
            if (z[a].size() != y.size())
                return false;
            for (std::size_t b = 0; b < y.size(); ++b)
                v[oz + a * 16 + b] = z[a][b];
        }
        v[leafIndex(f, "nx")] = static_cast<double>(x.size());
        v[leafIndex(f, "ny")] = static_cast<double>(y.size());
        change(i, std::move(v));
        return true;
    }

    void Build::nextDocument()
    {
        // (a gesture that already holds one began on that document: undo goes back to it)
        const bool held = std::any_of(gesture_.begin(), gesture_.end(), [](const Change& c) { return !c.paper.empty(); });
        if (!held)
        {
            Change c{-1, {}, {}, {}, std::nullopt, std::nullopt, false, {}, {}, {}};
            c.paper.push_back({name, notes, unknown_, document_, notes_});
            gesture_.push_back(std::move(c));
        }
        document_ = nextDocument_++;
        notes_.clear();
    }

    void Build::swapPaper(Paper& other) noexcept
    {
        name.swap(other.name);
        notes.swap(other.notes);
        unknown_.swap(other.unknown);
        std::swap(document_, other.document);
        notes_.swap(other.loadNotes);
    }

    // ---- what a load found ------------------------------------------------------------------------------------------
    void Build::addNote(LoadNote note)
    {
        note.load = loads_;
        note.id = nextNote_++;
        notes_.push_back(std::move(note));
    }

    void Build::replaceNotes(std::vector<LoadNote> next)
    {
        // (an empty list for an empty one too: the load's lines come after, and undo has to have this one to go back to)
        Change c{-1, {}, {}, {}, std::nullopt, std::nullopt, false, {}, {}, {}};
        c.loadNotes.push_back(std::move(next));
        gesture_.push_back(std::move(c));
        notes_.swap(gesture_.back().loadNotes.front());
    }

    void Build::setSpent(const std::vector<std::uint64_t>& ids, bool spent) noexcept
    {
        for (LoadNote& n : notes_)
            if (std::find(ids.begin(), ids.end(), n.id) != ids.end())
                n.spent = spent;
    }

    bool Build::stands(const LoadNote& n) const noexcept
    {
        if (n.spent || !n.changed())
            return !n.spent;
        const int f = fieldOf(n.path);
        if (f < 0)
            return true;
        const std::vector<double>& v = values_[static_cast<std::size_t>(f)];
        if (n.kind == LoadNote::Kind::kind || n.kind == LoadNote::Kind::shortened)
            return v == n.made;
        return n.index < v.size() && v[n.index] == n.has;
    }

    void Build::noteLoaded(const std::vector<int>& fields, const std::vector<LoadNote>& read)
    {
        const auto ours = [&](const LoadNote& n) {
            const int i = n.path.empty() ? -1 : fields_->indexOf(n.path);
            return i >= 0 && std::find(fields.begin(), fields.end(), i) != fields.end();
        };
        ++loads_;
        std::vector<LoadNote> next;
        for (const LoadNote& n : notes_)
            if (!ours(n))
                next.push_back(n);
        beginGesture();
        replaceNotes(std::move(next));
        endGesture();
        for (LoadNote n : read)
            if (ours(n) || n.kind == LoadNote::Kind::other)
            {
                n.file = false;
                n.spent = false;
                addNote(std::move(n));
            }
    }

    void Build::reset(BuildPart part)
    {
        beginGesture();
        if (part == BuildPart::Whole)
            nextDocument();
        for (std::size_t i = 0; i < fields_->all().size(); ++i)
        {
            const FieldInfo& f = fields_->all()[i];
            if (values_[i].empty() || f.section < 0)
                continue;
            if (inPart(fields_->sections()[static_cast<std::size_t>(f.section)].name, part))
                change(static_cast<int>(i), defaultsOf(f));
        }
        endGesture();
    }

    void Build::change(int field, std::vector<double> after)
    {
        const FieldInfo& f = fields_->all()[static_cast<std::size_t>(field)];
        clampValues(f, after);
        std::vector<double>& now = values_[static_cast<std::size_t>(field)];
        if (now == after)
            return;
        // The journal first: everything that can throw (an allocation: the change's copies, its source's, room for it
        // in the gesture or on the undo stack) before anything is changed, so a throw leaves the value, its source, the
        // undo and redo stacks and the open gesture as they were (the lead's ruling, 21 Dec, on VER's note to
        // abandonGesture). Then the value set, the redo dropped and the source removed, none of which throws; then the
        // value sent. A throw in the send (the host's bytes) leaves the change made and journaled: undo, or
        // abandonGesture, takes it back and sends again.
        Change c{field, now, after, {}, std::nullopt, std::nullopt, false, {}, {}, {}};
        // and it spends what a load said of the value it changes: the value is the person's own from here
        for (const LoadNote& n : notes_)
            if (!n.spent && n.path == f.path
                && (n.kind == LoadNote::Kind::shortened || n.kind == LoadNote::Kind::kind
                    || (n.index < now.size() && now[n.index] != after[n.index])))
                c.spent.push_back(n.id);
        // a person's edit of a field removes its source (the owner has decided it): in this same step, so undo puts it
        // back with the value; a tool sets its own after, in its gesture (changeSource joins this change)
        std::string path = sourcePathOf(f);
        const auto at = sources_.find(path);
        if (at != sources_.end())
        {
            c.sourcePath = std::move(path);
            c.sourceBefore = at->second;
            c.sourceByEdit = true;
        }
        Change* merge = nullptr;       // this gesture's change of the same field, which this one joins
        Change* sourceHad = nullptr;   // or of the same source, wherever it was first recorded
        std::vector<Change> step;      // outside a gesture: the step this change is
        if (gestureDepth_ > 0)
        {
            gesture_.reserve(gesture_.size() + 1);   // (before the pointers into it)
            // a source has one change in a gesture, wherever it was first recorded (this field's change, or a tool's
            // setSource between two sets: X's F1, 10 Dec): its before the gesture's start, its after the last write
            if (!c.sourcePath.empty())
                for (Change& had : gesture_)
                    if (had.sourcePath == c.sourcePath)
                    {
                        sourceHad = &had;
                        break;
                    }
            for (Change& had : gesture_)
                if (had.field == field)
                {
                    merge = &had;
                    merge->spent.reserve(merge->spent.size() + c.spent.size());
                    break;
                }
        }
        else
        {
            step.reserve(1);
            undo_.reserve(undo_.size() + 1);
            undoIds_.reserve(undoIds_.size() + 1);
        }

        // nothing below throws but the send
        keptHash_.forget();
        now = std::move(after);
        dropRedo();
        setSpent(c.spent, true);
        if (at != sources_.end())
            sources_.erase(at);
        if (gestureDepth_ > 0)
        {
            if (sourceHad != nullptr)
            {
                sourceHad->sourceAfter = std::nullopt;
                c.sourcePath.clear();
                c.sourceBefore.reset();
            }
            if (merge != nullptr)
            {
                merge->after.swap(c.after);
                merge->spent.insert(merge->spent.end(), c.spent.begin(), c.spent.end());   // (its room made above)
                if (!c.sourcePath.empty())   // (none of this gesture's changes had it: this one starts it)
                {
                    merge->sourcePath = std::move(c.sourcePath);
                    merge->sourceBefore = std::move(c.sourceBefore);
                    merge->sourceAfter = std::nullopt;
                    merge->sourceByEdit = true;
                }
            }
            else
                gesture_.push_back(std::move(c));
        }
        else
        {
            step.push_back(std::move(c));
            undo_.push_back(std::move(step));
            undoIds_.push_back(nextStep_++);
        }
        send(field);
    }

    void Build::beginGesture()
    {
        beginLevel(0);
    }

    // A bare end ends the innermost bare level (H2, 22 Dec: a bare gesture ended before a scope begun inside it must not
    // take the scope's number, or the scope's end then finds nothing and the gesture stays open for good); the innermost
    // of any kind only when no bare one is open.
    void Build::endGesture()
    {
        if (gestureDepth_ == 0)
            return;
        const auto bare = std::find(gestureLevels_.rbegin(), gestureLevels_.rend(), std::uint64_t{0});
        if (bare != gestureLevels_.rend())
            std::rotate(std::prev(bare.base()), bare.base(), gestureLevels_.end());   // (its 0 last: the one endLevel takes)
        endLevel();
    }

    void Build::beginLevel(std::uint64_t number)
    {
        gestureLevels_.push_back(number);   // (first: the one thing that can throw, before anything moves)
        if (gestureDepth_ == 0)
            forgetEnded();   // (a new gesture: the one before is no longer "just ended", and its held redo is not this one's)
        ++gestureDepth_;
    }

    // The innermost level's end (the last number in gestureLevels_): the one step when it was the last level.
    void Build::endLevel()
    {
        if (gestureDepth_ == 0)
            return;
        if (gestureDepth_ == 1)
            dropUnchanged();
        // room for the step first, as change() journals first (VER, 21 Dec): an allocation failing here leaves the
        // gesture open with all it holds, which abandonGesture() then takes back; nothing below throws
        if (gestureDepth_ == 1 && !gesture_.empty())
        {
            undo_.reserve(undo_.size() + 1);
            undoIds_.reserve(undoIds_.size() + 1);
        }
        --gestureDepth_;
        gestureLevels_.pop_back();
        if (gestureDepth_ > 0)
            return;
        if (!gesture_.empty())
        {
            undo_.push_back(std::move(gesture_));
            endedStep_ = nextStep_;
            undoIds_.push_back(nextStep_++);
            gesture_.clear();   // (the held redo stays held: abandonGesture may still take this step back)
        }
        else
        {
            // nothing in it, or nothing that ended changed: no step, and the redo it had dropped is the owner's again
            restoreRedo();
            endedStep_ = 0;
        }
    }

    // A change whose value ended where it began is none (as change() makes none of a write of the same value): a drag out
    // and back. The source its first move removed is put back, unless a tool or a file has spoken for it since. The one
    // thing here that can throw is that putting back: it comes first and may be done again, so a throw leaves the gesture
    // open with all it holds, for abandonGesture or another endGesture.
    void Build::dropUnchanged()
    {
        for (Change& c : gesture_)
            if (c.field >= 0 && c.before == c.after && c.sourceByEdit)
            {
                putSource(c.sourcePath, c.sourceBefore);
                c.sourcePath.clear();
                c.sourceBefore.reset();
                c.sourceByEdit = false;
            }
        // (and so with what a load said of a value that is back where it was)
        for (Change& c : gesture_)
            if (!c.spent.empty())
                for (LoadNote& n : notes_)
                    if ((c.before == c.after
                         || (n.kind != LoadNote::Kind::shortened && n.kind != LoadNote::Kind::kind
                             && n.index < c.before.size() && c.before[n.index] == c.after[n.index]))
                        && std::find(c.spent.begin(), c.spent.end(), n.id) != c.spent.end())
                    {
                        n.spent = false;
                        std::erase(c.spent, n.id);   // (and its redo does not spend it)
                    }
        // A change about to go cannot give back what it spent of a list this gesture has put aside (a load after it, in the
        // same gesture): given back there now, for the undo that brings that list back.
        for (const Change& c : gesture_)
            if (!c.spent.empty() && c.before == c.after)
                for (Change& held : gesture_)
                {
                    const auto giveBack = [&c](std::vector<LoadNote>& list) {
                        for (LoadNote& n : list)
                            if (std::find(c.spent.begin(), c.spent.end(), n.id) != c.spent.end())
                                n.spent = false;
                    };
                    for (Paper& p : held.paper)
                        giveBack(p.loadNotes);
                    for (std::vector<LoadNote>& list : held.loadNotes)
                        giveBack(list);
                }
        std::erase_if(gesture_, [](const Change& c) {
            return c.paper.empty() && c.loadNotes.empty() && (c.field < 0 || c.before == c.after)
                   && (c.sourcePath.empty() || c.sourceBefore == c.sourceAfter);
        });
        // a load of what the build already was: another document, and no step for a person to take back
        // (nor for a part's load that changed only what is said of it)
        if (std::all_of(gesture_.begin(), gesture_.end(),
                        [](const Change& c) { return !c.paper.empty() || !c.loadNotes.empty(); }))
            gesture_.clear();
    }

    GestureScope Build::gesture()
    {
        const std::uint64_t number = nextLevel_++;
        beginLevel(number);
        return GestureScope(*this, number);
    }

    int Build::closeAllGestures()
    {
        int closed = 0;
        while (gestureDepth_ > 0)
        {
            try
            {
                endGesture();
            }
            catch (...)
            {
                // (as GestureScope::end: the outermost level's end failed for memory, the gesture still open with all
                // it holds; taken back whole and closed, so no level is left open behind the count)
                abandonGesture();
                endGesture();
            }
            ++closed;
        }
        return closed;
    }

    GestureScope& GestureScope::operator=(GestureScope&& other) noexcept
    {
        if (this != &other)
        {
            end();
            build_ = other.build_;
            level_ = other.level_;
            other.build_ = nullptr;
        }
        return *this;
    }

    void GestureScope::end() noexcept
    {
        Build* const build = build_;
        build_ = nullptr;
        if (build == nullptr)
            return;
        // its own level alone; nothing when its level was closed over its head. Levels opened inside it and still open
        // keep the gesture open: the step ends when the last level does, whichever order they end in.
        auto& levels = build->gestureLevels_;
        const auto at = std::find(levels.begin(), levels.end(), level_);
        if (at == levels.end())
            return;
        std::rotate(at, at + 1, levels.end());   // (its number last: the one endLevel takes away)
        try
        {
            build->endLevel();
        }
        catch (...)
        {
            // (the step's room, or a source put back (dropUnchanged), failed: the gesture is still open, with all it
            // holds; taken back whole, it is empty, and its end then allocates nothing. Should the take-back's own
            // put-back fail too, memory gone for good, the throw leaves this noexcept end and ends the application:
            // accepted (H2, 22 Dec), as with any allocation the frame cannot do without)
            build->abandonGesture();
            build->endLevel();   // (its own: still last)
        }
    }

    bool Build::abandonGesture()
    {
        if (gestureDepth_ > 0)
        {
            revert(gesture_);
            gesture_.clear();
            restoreRedo();
            return true;
        }
        if (endedStep_ == 0 || undoIds_.empty() || undoIds_.back() != endedStep_)
        {
            forgetEnded();
            return false;
        }
        std::vector<Change> step = std::move(undo_.back());
        undo_.pop_back();
        undoIds_.pop_back();
        revert(step);
        restoreRedo();
        endedStep_ = 0;
        return true;
    }

    void Build::revert(std::vector<Change>& step)
    {
        for (auto it = step.rbegin(); it != step.rend(); ++it)
        {
            if (it->field >= 0)
            {
                keptHash_.forget();
                values_[static_cast<std::size_t>(it->field)] = it->before;
                send(it->field);
            }
            if (!it->sourcePath.empty())
                putSource(it->sourcePath, it->sourceBefore);
            if (!it->spent.empty())
                setSpent(it->spent, false);
            if (!it->loadNotes.empty())
                notes_.swap(it->loadNotes.front());
            if (!it->paper.empty())
                swapPaper(it->paper.front());
        }
    }

    void Build::dropRedo()
    {
        if (gestureDepth_ > 0)
        {
            if (!redoHeld_)
            {
                heldRedo_ = std::move(redo_);
                heldRedoIds_ = std::move(redoIds_);
                redoHeld_ = true;
            }
        }
        else
            forgetEnded();   // (an edit outside a gesture: the gesture before is no longer on top untouched)
        redo_.clear();
        redoIds_.clear();
    }

    void Build::restoreRedo()
    {
        if (redoHeld_)
        {
            redo_ = std::move(heldRedo_);
            redoIds_ = std::move(heldRedoIds_);
        }
        heldRedo_.clear();
        heldRedoIds_.clear();
        redoHeld_ = false;
    }

    void Build::forgetEnded()
    {
        endedStep_ = 0;
        heldRedo_.clear();
        heldRedoIds_.clear();
        redoHeld_ = false;
    }

    bool Build::undo()
    {
        if (gestureDepth_ > 0 || undo_.empty())
            return false;
        forgetEnded();
        std::vector<Change> step = std::move(undo_.back());
        undo_.pop_back();
        redoIds_.push_back(undoIds_.back());
        undoIds_.pop_back();
        revert(step);
        redo_.push_back(std::move(step));
        return true;
    }

    bool Build::redo()
    {
        if (gestureDepth_ > 0 || redo_.empty())
            return false;
        forgetEnded();
        std::vector<Change> step = std::move(redo_.back());
        redo_.pop_back();
        undoIds_.push_back(redoIds_.back());
        redoIds_.pop_back();
        for (Change& c : step)
        {
            if (!c.paper.empty())
                swapPaper(c.paper.front());
            if (c.field >= 0)
            {
                keptHash_.forget();
                values_[static_cast<std::size_t>(c.field)] = c.after;
                send(c.field);
            }
            if (!c.sourcePath.empty())
                putSource(c.sourcePath, c.sourceAfter);
            if (!c.spent.empty())
                setSpent(c.spent, true);
            if (!c.loadNotes.empty())
                notes_.swap(c.loadNotes.front());
        }
        undo_.push_back(std::move(step));
        return true;
    }

    // ---- each field's source ----------------------------------------------------------------------------------------

    const std::vector<std::string>& Build::confidences()
    {
        static const std::vector<std::string> list = {"published", "derived", "recalled", "class", "fitted", "estimate"};
        return list;
    }

    namespace
    {
        bool readSource(const std::string& text, Build::FieldSource& out)
        {
            const ordered_json e = ordered_json::parse(text, nullptr, false);
            if (e.is_discarded() || !e.is_object())
                return false;
            out = {};
            if (const auto it = e.find("source"); it != e.end() && it->is_string())
                out.source = it->get<std::string>();
            if (const auto it = e.find("confidence"); it != e.end() && it->is_string())
                out.confidence = it->get<std::string>();
            return true;
        }

        bool knownConfidence(const std::string& c)
        {
            const auto& list = Build::confidences();
            return std::find(list.begin(), list.end(), c) != list.end();
        }
    } // namespace

    bool Build::source(std::string_view path, FieldSource& out) const
    {
        const auto at = sources_.find(std::string(path));
        return at != sources_.end() && readSource(at->second, out);
    }

    std::vector<std::pair<std::string, Build::FieldSource>> Build::sources() const
    {
        std::vector<std::pair<std::string, FieldSource>> out;
        for (const auto& [path, text] : sources_)
            if (FieldSource s; readSource(text, s))
                out.emplace_back(path, std::move(s));
        return out;
    }

    void Build::putSource(const std::string& path, const std::optional<std::string>& entry)
    {
        if (entry)
            sources_[path] = *entry;
        else
            sources_.erase(path);
    }

    void Build::changeSource(const std::string& path, std::optional<std::string> after)
    {
        const auto at = sources_.find(path);
        std::optional<std::string> before;
        if (at != sources_.end())
            before = at->second;
        if (before == after)
            return;
        putSource(path, after);
        dropRedo();
        if (gestureDepth_ > 0)
        {
            // joins this gesture's change of the same source (a field's set removed it: the tool's entry replaces that)
            for (Change& had : gesture_)
                if (had.sourcePath == path)
                {
                    had.sourceAfter = std::move(after);
                    had.sourceByEdit = false;
                    return;
                }
            gesture_.push_back(Change{-1, {}, {}, path, std::move(before), std::move(after), false, {}, {}, {}});
        }
        else
        {
            undo_.push_back({Change{-1, {}, {}, path, std::move(before), std::move(after), false, {}, {}, {}}});
            undoIds_.push_back(nextStep_++);
        }
    }

    bool Build::setSource(std::string_view path, const FieldSource& s)
    {
        return setSources({{std::string(path), s}});
    }

    bool Build::setSources(const std::vector<std::pair<std::string, FieldSource>>& many)
    {
        // a path as set_fields names it, without "spec." (the one spelling: X's F2, 10 Dec; a "spec." path would never
        // be found by a person's edit of its field)
        for (const auto& [path, s] : many)
            if (path.empty() || path.rfind("spec.", 0) == 0 || !knownConfidence(s.confidence))
                return false;
        beginGesture();
        for (const auto& [path, s] : many)
        {
            ordered_json e = ordered_json::object();
            e["source"] = s.source;
            e["confidence"] = s.confidence;
            changeSource(path, e.dump());
        }
        endGesture();
        return true;
    }

    bool Build::removeSource(std::string_view path)
    {
        if (sources_.find(std::string(path)) == sources_.end())
            return false;
        changeSource(std::string(path), std::nullopt);
        return true;
    }

    std::string Build::sourceNotes() const
    {
        std::vector<std::string> odd;
        for (const auto& [path, text] : sources_)
        {
            const ordered_json e = ordered_json::parse(text, nullptr, false);
            if (path.rfind("spec.", 0) == 0)
                odd.push_back(path + " (a path is written without \"spec.\")");
            else if (e.is_discarded() || !e.is_object())
                odd.push_back(path + " (not an object)");
            else if (!e.contains("source") || !e["source"].is_string())
                odd.push_back(path + " (no \"source\")");
            else if (!e.contains("confidence") || !e["confidence"].is_string()
                     || !knownConfidence(e["confidence"].get<std::string>()))
                odd.push_back(path + " " + (e.contains("confidence") ? e["confidence"].dump() : std::string("(no \"confidence\")")));
        }
        if (odd.empty())
            return {};
        std::string list, known;
        for (const std::string& o : odd)
            list += (list.empty() ? "" : ", ") + o;
        for (const std::string& c : confidences())
            known += (known.empty() ? "" : ", ") + c;
        return std::to_string(odd.size()) + (odd.size() == 1 ? " source does" : " sources do")
               + " not state a source and a confidence of the list (" + known + "), kept as written: " + list;
    }

    std::string Build::sourcesText() const
    {
        if (sources_.empty())
            return {};
        ordered_json o = ordered_json::object();
        for (const auto& [path, text] : sources_)
        {
            const ordered_json e = ordered_json::parse(text, nullptr, false);
            o[path] = e.is_discarded() ? ordered_json(text) : e;
        }
        return o.dump();
    }

    // ---- the simulator ----------------------------------------------------------------------------------------------

    std::vector<unsigned char> Build::bytes(int field) const
    {
        const FieldInfo& f = fields_->all()[static_cast<std::size_t>(field)];
        std::vector<unsigned char> out(f.size, 0);
        const std::vector<double>& v = values_[static_cast<std::size_t>(field)];
        std::size_t at = 0;
        for (const FieldInfo::Leaf& leaf : f.leaves)
        {
            const std::size_t step = scalarBytes(leaf.scalar);
            for (std::size_t k = 0; k < leaf.count && at + k < v.size(); ++k)
                if (leaf.offset + (k + 1) * step <= out.size())
                    writeScalar(out.data() + leaf.offset + k * step, leaf.scalar, v[at + k]);
            at += leaf.count;
        }
        return out;
    }

    void Build::send(int field)
    {
        if (host_ == nullptr)
            return;
        const std::vector<unsigned char> b = bytes(field);
        if (!host_->setBytes(fields_->ref(field), b.data(), b.size()))
            waiting_.insert(field);
        else
            waiting_.erase(field);
    }

    void Build::attach(SimHost* host)
    {
        host_ = host;
        waiting_.clear();
        if (host_ == nullptr)
            return;
        for (std::size_t i = 0; i < values_.size(); ++i)
            if (!values_[i].empty())
                send(static_cast<int>(i));
    }

    bool Build::flush()
    {
        if (host_ == nullptr)
            return true;
        const std::set<int> again = waiting_;
        for (const int f : again)
            send(f);
        return waiting_.empty();
    }

    void Build::rebind(const Fields& fields)
    {
        const Fields* old = fields_;
        // The same fields in the same order (a quality change; the compile of the program the preview read): the
        // undo steps, which name fields by index, still hold.
        bool same = old->all().size() == fields.all().size();
        for (std::size_t i = 0; same && i < fields.all().size(); ++i)
        {
            const FieldInfo& a = old->all()[i];
            const FieldInfo& b = fields.all()[i];
            same = a.path == b.path && a.type == b.type && a.size == b.size && a.count == b.count;
        }
        std::vector<std::vector<double>> oldValues = std::move(values_);
        fields_ = &fields;
        defaults();
        for (std::size_t i = 0; i < old->all().size(); ++i)
        {
            if (oldValues[i].empty())
                continue;
            const FieldInfo& was = old->all()[i];
            const int now = fields_->indexOf(was.path);
            if (now < 0)
                continue;
            const FieldInfo& is = fields_->all()[static_cast<std::size_t>(now)];
            if (is.type == was.type && values_[static_cast<std::size_t>(now)].size() == oldValues[i].size())
            {
                values_[static_cast<std::size_t>(now)] = oldValues[i];
                clampValues(is, values_[static_cast<std::size_t>(now)]);
            }
        }
        if (!same)
        {
            undo_.clear();
            redo_.clear();
            undoIds_.clear();
            redoIds_.clear();
            gesture_.clear();
            forgetEnded();
        }
        attach(host_);
    }

    // ---- files ------------------------------------------------------------------------------------------------------

    std::vector<double> Build::knockTable() const
    {
        const int f = fieldOf("ecu.maps.knockLimit"), aside = fieldOf("ecu.maps.knockLimitAuto"), key = fieldOf("ecu.maps.knockLimitKey");
        if (f < 0 || aside < 0 || key < 0 || values_[static_cast<std::size_t>(aside)][0] != 0.0)
            return {};
        const FieldInfo& info = fields_->all()[static_cast<std::size_t>(f)];
        const std::vector<double>& v = values_[static_cast<std::size_t>(f)];
        const auto extent = [&](const char* leaf) {
            return static_cast<std::size_t>(std::clamp(v[leafIndex(info, leaf)], 0.0, 16.0));
        };
        const std::size_t nx = extent("nx"), ny = extent("ny"), x = leafIndex(info, "x"), y = leafIndex(info, "y"), z = leafIndex(info, "z");
        // (what a file keeps of it, so that the table read back is the table written)
        std::vector<double> out{values_[static_cast<std::size_t>(key)][0], static_cast<double>(nx), static_cast<double>(ny)};
        for (std::size_t i = 0; i < nx; ++i)
            out.push_back(v[x + i]);
        for (std::size_t j = 0; j < ny; ++j)
            out.push_back(v[y + j]);
        for (std::size_t i = 0; i < nx; ++i)
            for (std::size_t j = 0; j < ny; ++j)
                out.push_back(v[z + i * 16 + j]);
        return out;
    }

    void Build::rememberKnocking(const std::vector<std::vector<bool>>& cells)
    {
        std::vector<double> table = knockTable();
        if (table.empty())
            return;
        std::erase_if(knocking_, [&](const Knocking& k) { return k.table == table; });
        if (knocking_.size() >= kKnockingKept)
            knocking_.erase(knocking_.begin());
        knocking_.push_back({std::move(table), cells});
    }

    std::vector<std::vector<bool>> Build::stillKnocking() const
    {
        if (knocking_.empty())
            return {};
        const std::vector<double> table = knockTable();
        for (const Knocking& k : knocking_)
            if (k.table == table)
                return k.cells;
        return {};
    }

    std::string Build::save(BuildPart part) const
    {
        ordered_json root;
        root["format"] = "tee-build";
        root["version"] = 1;
        if (part != BuildPart::Whole)
            root["part"] = partName(part);
        root["name"] = name;
        root["notes"] = notes;
        // each field's source: this part's sections' entries (a path's first word its section), path order; none, no key
        {
            ordered_json src = ordered_json::object();
            for (const auto& [path, text] : sources_)
            {
                if (!inPart(split(path).front(), part))
                    continue;
                const ordered_json e = ordered_json::parse(text, nullptr, false);
                if (!e.is_discarded())
                    src[path] = e;
            }
            if (!src.empty())
                root["sources"] = src;
        }
        ordered_json spec = ordered_json::object();
        for (const Section& s : fields_->sections())
            if (inPart(s.name, part))
                spec[s.name] = ordered_json::object();
        for (std::size_t i = 0; i < values_.size(); ++i)
        {
            const FieldInfo& f = fields_->all()[i];
            if (values_[i].empty() || !inFile(f) || f.section < 0)
                continue;
            if (!inPart(fields_->sections()[static_cast<std::size_t>(f.section)].name, part))
                continue;
            std::vector<std::string> tokens = split(f.path);
            tokens.erase(tokens.begin());   // "spec"
            ordered_json& at = place(spec, tokens);
            const std::vector<double>& v = values_[i];
            switch (f.kind)
            {
                case FieldKind::Switch: at = v[0] != 0.0; break;
                case FieldKind::Choice:
                {
                    const long c = std::lround(v[0] - f.minimum.value_or(0.0));
                    if (c >= 0 && static_cast<std::size_t>(c) < f.choices.size())
                        at = f.choices[static_cast<std::size_t>(c)];
                    else
                        at = v[0];
                    break;
                }
                case FieldKind::Integer: at = static_cast<long long>(std::llround(v[0])); break;
                case FieldKind::Array:
                {
                    ordered_json a = ordered_json::array();
                    for (const double x : v)
                        if (f.scalar == Scalar::Bool)
                            a.push_back(x != 0.0);
                        else if (f.scalar == Scalar::Int)
                            a.push_back(static_cast<long long>(std::llround(x)));
                        else
                            a.push_back(x);
                    at = a;
                    break;
                }
                case FieldKind::Curve:
                {
                    const std::size_t n = static_cast<std::size_t>(v[leafIndex(f, "n")]);
                    ordered_json x = ordered_json::array(), y = ordered_json::array();
                    for (std::size_t k = 0; k < n && k < 16; ++k)
                    {
                        x.push_back(v[leafIndex(f, "x") + k]);
                        y.push_back(v[leafIndex(f, "y") + k]);
                    }
                    at = ordered_json{{"x", x}, {"y", y}};
                    break;
                }
                case FieldKind::Map:
                {
                    const std::size_t nx = static_cast<std::size_t>(v[leafIndex(f, "nx")]);
                    const std::size_t ny = static_cast<std::size_t>(v[leafIndex(f, "ny")]);
                    ordered_json x = ordered_json::array(), y = ordered_json::array(), z = ordered_json::array();
                    for (std::size_t k = 0; k < nx && k < 16; ++k)
                        x.push_back(v[leafIndex(f, "x") + k]);
                    for (std::size_t k = 0; k < ny && k < 16; ++k)
                        y.push_back(v[leafIndex(f, "y") + k]);
                    for (std::size_t a = 0; a < nx && a < 16; ++a)
                    {
                        ordered_json row = ordered_json::array();
                        for (std::size_t b = 0; b < ny && b < 16; ++b)
                            row.push_back(v[leafIndex(f, "z") + a * 16 + b]);
                        z.push_back(row);
                    }
                    at = ordered_json{{"x", x}, {"y", y}, {"z", z}};
                    break;
                }
                case FieldKind::Number:
                case FieldKind::Rev: at = v[0]; break;
            }
        }
        // the knock-limit table's cells that still knock, by [speed, load] on its grid, under the table's key
        if (inPart("ecu", part))
        {
            const std::vector<std::vector<bool>> still = stillKnocking();
            ordered_json cells = ordered_json::array();
            for (std::size_t i = 0; i < still.size(); ++i)
                for (std::size_t j = 0; j < still[i].size(); ++j)
                    if (still[i][j])
                        cells.push_back(ordered_json::array({i, j}));
            if (!cells.empty())
                root["stillKnocking"] = {{"key", std::llround(get("ecu.maps.knockLimitKey"))}, {"cells", cells}};
        }
        // what this program does not know, where the file had it
        for (const auto& [path, text] : unknown_)
        {
            if (!inPart(split(path).front(), part))
                continue;
            ordered_json value = ordered_json::parse(text, nullptr, false);
            if (!value.is_discarded())
                place(spec, split(path)) = value;
        }
        root["spec"] = spec;
        return root.dump(2) + "\n";
    }

    bool Build::load(std::string_view json, BuildPart part, std::vector<std::string>& warnings, std::string& error)
    {
        const ordered_json root = ordered_json::parse(json, nullptr, false);
        if (root.is_discarded() || !root.is_object())
        {
            error = "not JSON, or not an object";
            return false;
        }
        if (root.value("format", std::string()) != "tee-build")
        {
            error = "its \"format\" is not \"tee-build\"";
            return false;
        }
        std::vector<LoadNote> found;   // (loadNotes: the same as `warnings`, as data)
        using Note = LoadNote::Kind;
        const auto ofFile = [&](std::string line) {
            LoadNote n;
            n.line = line;
            found.push_back(std::move(n));
            warnings.push_back(std::move(line));
        };
        if (root.value("version", 0) > 1)
            ofFile("a build of version " + std::to_string(root.value("version", 0))
                   + ", newer than this application's (1): read as far as it goes");
        BuildPart filePart = BuildPart::Whole;
        if (root.contains("part") && !partFromName(root.value("part", std::string()), filePart))
        {
            error = "its \"part\" is none of whole, engine, car, tune";
            return false;
        }
        if (part != BuildPart::Whole && filePart != BuildPart::Whole && filePart != part)
        {
            error = std::string("the file is the ") + partName(filePart) + "'s, not the " + partName(part) + "'s";
            return false;
        }
        if (part == BuildPart::Whole)
            part = filePart;
        const ordered_json* spec = root.contains("spec") ? &root["spec"] : nullptr;
        if (spec != nullptr && !spec->is_object())
        {
            error = "its \"spec\" is not an object";
            return false;
        }
        const ordered_json empty = ordered_json::object();
        if (spec == nullptr)
            spec = &empty;
        // each field's source: kept whole as written, never applied to a value; this part's sections' entries
        std::map<std::string, std::string> fileSources;
        if (const auto it = root.find("sources"); it != root.end())
        {
            if (!it->is_object())
                ofFile("its \"sources\" is not an object: not read");
            else
                for (const auto& [path, entry] : it->items())
                    if (!path.empty() && inPart(split(path).front(), part))
                        fileSources[path] = entry.dump();
        }

        beginGesture();
        if (part == BuildPart::Whole)
        {
            nextDocument();
            name = root.value("name", std::string());
            notes = root.value("notes", std::string());
        }
        std::vector<std::string> outOfRange;   // each with its numbers: "spec.engine.idleTrim 1500 to 800"
        const auto note = [&](Note kind, const FieldInfo& f, std::size_t index, double had, double has) {
            LoadNote n;
            n.kind = kind;
            n.path = f.path;
            n.index = index;
            n.had = had;
            n.has = has;
            found.push_back(std::move(n));
        };
        const auto shortened = [&](const FieldInfo& f, std::size_t had, std::size_t has) {
            note(Note::shortened, f, 0, static_cast<double>(had), static_cast<double>(has));
            warnings.push_back(f.path + ": " + std::to_string(had) + " entries, the first " + std::to_string(has) + " read");
        };
        for (std::size_t i = 0; i < values_.size(); ++i)
        {
            const FieldInfo& f = fields_->all()[i];
            if (values_[i].empty() || f.section < 0)
                continue;
            if (!inPart(fields_->sections()[static_cast<std::size_t>(f.section)].name, part))
                continue;
            std::vector<std::string> tokens = split(f.path);
            tokens.erase(tokens.begin());
            const ordered_json* at = find(*spec, tokens);
            std::vector<double> v = defaultsOf(f);
            if (at != nullptr && inFile(f))
            {
                const auto number = [&](const ordered_json& j, double& out) {
                    if (j.is_number())
                        out = j.get<double>();
                    else if (j.is_boolean())
                        out = j.get<bool>() ? 1.0 : 0.0;
                    else if (j.is_string() && !f.choices.empty() && f.choiceIndex(j.get<std::string>()) >= 0)
                        out = f.minimum.value_or(0.0) + f.choiceIndex(j.get<std::string>());
                    else
                        return false;
                    return true;
                };
                bool ok = true;
                if (f.kind == FieldKind::Curve || f.kind == FieldKind::Map)
                {
                    // A point or a cell that is not a number, or is missing, is a table of the wrong kind: left out, the
                    // rest would stand beside it one place off.
                    constexpr std::size_t kMost = 16;
                    const auto numbers = [](const ordered_json& list) {
                        return list.is_array() && std::all_of(list.begin(), list.end(), [](const ordered_json& e) { return e.is_number(); });
                    };
                    const auto axis = [&](const char* key, std::vector<double>& out) {
                        out.clear();
                        if (!at->is_object() || !at->contains(key) || !numbers((*at)[key]))
                            return false;
                        for (const ordered_json& e : (*at)[key])
                            if (out.size() < kMost)
                                out.push_back(e.get<double>());
                        return true;
                    };
                    std::vector<double> x, y;
                    ok = axis("x", x) && axis("y", y);
                    std::size_t had = 0, read = kMost;   // more than there is room for
                    if (ok)
                        had = std::max((*at)["x"].size(), (*at)["y"].size());
                    if (ok && f.kind == FieldKind::Curve)
                        ok = (*at)["x"].size() == (*at)["y"].size();
                    else if (ok)
                    {
                        const std::size_t nx = (*at)["x"].size(), ny = (*at)["y"].size();
                        ok = at->contains("z") && (*at)["z"].is_array() && (*at)["z"].size() >= nx;
                        std::size_t cells = 0;
                        if (ok)
                            for (const ordered_json& row : (*at)["z"])
                            {
                                ok = ok && numbers(row) && row.size() >= ny;
                                cells = std::max(cells, row.size());
                            }
                        if (ok && had <= kMost && (*at)["z"].size() > nx)   // rows, or cells, no point stands for
                            had = (*at)["z"].size(), read = nx;
                        else if (ok && had <= kMost && cells > ny)
                            had = cells, read = ny;
                    }
                    if (ok && had > read)
                        shortened(f, had, read);
                    if (ok && f.kind == FieldKind::Curve)
                    {
                        for (std::size_t k = 0; k < x.size(); ++k)
                        {
                            v[leafIndex(f, "x") + k] = x[k];
                            v[leafIndex(f, "y") + k] = y[k];
                        }
                        v[leafIndex(f, "n")] = static_cast<double>(x.size());
                    }
                    else if (ok)
                    {
                        for (std::size_t k = 0; k < x.size(); ++k)
                            v[leafIndex(f, "x") + k] = x[k];
                        for (std::size_t k = 0; k < y.size(); ++k)
                            v[leafIndex(f, "y") + k] = y[k];
                        const ordered_json& z = (*at)["z"];
                        for (std::size_t a = 0; a < x.size() && a < z.size(); ++a)
                            for (std::size_t b = 0; b < y.size() && b < z[a].size(); ++b)
                                v[leafIndex(f, "z") + a * 16 + b] = z[a][b].get<double>();
                        v[leafIndex(f, "nx")] = static_cast<double>(x.size());
                        v[leafIndex(f, "ny")] = static_cast<double>(y.size());
                    }
                }
                else if (f.kind == FieldKind::Array)
                {
                    ok = at->is_array();
                    for (std::size_t k = 0; ok && k < at->size() && k < v.size(); ++k)
                        ok = number((*at)[k], v[k]);
                    if (ok && at->size() > v.size())
                        shortened(f, at->size(), v.size());
                }
                else
                    ok = number(*at, v[0]);
                if (!ok)
                {
                    warnings.push_back(f.path + ": not a value of its kind (" + kindName(f.kind) + "): its default");
                    v = defaultsOf(f);
                    note(Note::kind, f, 0, 0.0, v.empty() ? 0.0 : v.front());
                }
                else if (!f.table())
                {
                    for (std::size_t k = 0; k < v.size(); ++k)
                        if (underStatedLeast(f.path, v[k]))
                        {
                            const double x = v[k];
                            note(Note::refused, f, k, x, 0.0);
                            char line[200];
                            std::snprintf(line, sizeof line,
                                          ": %.4g m is under the least stated bore, %.3g m: refused, derived (0)", x,
                                          statedLeast(f.path));
                            warnings.push_back(f.path + line);
                            v = defaultsOf(f);
                            break;
                        }
                    for (std::size_t k = 0; k < v.size(); ++k)
                        if (const double has = f.clamp(v[k]); has != v[k])
                        {
                            const bool out = f.hasRange() && (v[k] < std::min(*f.minimum, *f.maximum)
                                                              || v[k] > std::max(*f.minimum, *f.maximum));
                            note(out ? Note::cut : Note::whole, f, k, v[k], has);
                            char numbers[80];
                            std::snprintf(numbers, sizeof numbers, " %.6g to %.6g", v[k], has);
                            outOfRange.push_back(f.path + (v.size() > 1 ? "[" + std::to_string(k) + "]" : "") + numbers);
                        }
                }
            }
            change(static_cast<int>(i), std::move(v));
            for (LoadNote& n : found)
                if (n.path == f.path && (n.kind == Note::kind || n.kind == Note::shortened))
                    n.made = values_[i];
        }
        // the sources as the file states them (after the values, whose changes removed their fields' entries: these
        // replace them in the same step): a whole build replaces the object, a part's file its sections' entries
        {
            for (Change& c : gesture_)   // (the file speaks for each now, also by leaving one out)
                if (!c.sourcePath.empty() && inPart(split(c.sourcePath).front(), part))
                    c.sourceByEdit = false;
            std::vector<std::string> paths;
            for (const auto& [path, text] : sources_)
                if (inPart(split(path).front(), part))
                    paths.push_back(path);
            for (const std::string& path : paths)
                if (fileSources.find(path) == fileSources.end())
                    changeSource(path, std::nullopt);
            for (auto& [path, text] : fileSources)
                changeSource(path, std::move(text));
        }
        ++loads_;
        if (part != BuildPart::Whole)
        {
            // (a part's: the lines of its own sections go, with what is said of the file before; the rest stand)
            std::vector<LoadNote> next;
            for (const LoadNote& n : notes_)   // (a note's path, when it has one, begins "spec.")
                if (!n.path.empty() && !inPart(split(n.path.substr(5)).front(), part))
                    next.push_back(n);
            replaceNotes(std::move(next));
        }
        endGesture();
        for (LoadNote& n : found)
        {
            n.file = part == BuildPart::Whole;
            addNote(std::move(n));
        }
        if (!outOfRange.empty())
        {
            std::string list;
            for (const std::string& p : outOfRange)
                list += (list.empty() ? "" : ", ") + p;
            warnings.push_back("outside their ranges, clamped: " + list);
        }

        // the cells of its knock-limit table that still knock: of the table with that key, which is the one just read
        if (const auto at = root.find("stillKnocking"); at != root.end() && inPart("ecu", part) && at->is_object()
                                                        && at->contains("key") && (*at)["key"].is_number()
                                                        && at->contains("cells") && (*at)["cells"].is_array()
                                                        && (*at)["key"].get<double>() == get("ecu.maps.knockLimitKey"))
        {
            std::vector<std::vector<bool>> still;
            for (const ordered_json& c : (*at)["cells"])
                if (c.is_array() && c.size() == 2 && c[0].is_number_unsigned() && c[1].is_number_unsigned())
                {
                    const auto i = c[0].get<std::size_t>(), j = c[1].get<std::size_t>();
                    if (i >= 16 || j >= 16)
                        continue;
                    if (still.size() <= i)
                        still.resize(i + 1, std::vector<bool>(16, false));
                    still[i][j] = true;
                }
            rememberKnocking(still);
        }

        // what the program does not know: kept, and written back
        std::vector<std::string> leaves;
        leavesOf(*spec, "", leaves);
        std::vector<std::string> kept;
        for (auto it = unknown_.begin(); it != unknown_.end();)
            it = inPart(split(it->first).front(), part) ? unknown_.erase(it) : std::next(it);
        for (const std::string& leaf : leaves)
        {
            const std::string path = "spec." + leaf;
            if (fields_->indexOf(path) >= 0)
                continue;
            // a table's own fields ("engine.torqueShape.x") are its field's
            bool inside = false;
            for (const FieldInfo& f : fields_->all())
                if (f.table() && path.size() > f.path.size() && path.compare(0, f.path.size(), f.path) == 0
                    && path[f.path.size()] == '.')
                    inside = true;
            if (inside || !inPart(split(leaf).front(), part))
                continue;
            const ordered_json* at = find(*spec, split(leaf));
            if (at == nullptr)
                continue;
            unknown_[leaf] = at->dump();
            kept.push_back(path);
            LoadNote n;
            n.kind = Note::kept;
            n.path = path;
            n.file = part == BuildPart::Whole;
            addNote(std::move(n));
        }
        if (!kept.empty())
        {
            std::string list;
            for (const std::string& p : kept)
                list += (list.empty() ? "" : ", ") + p;
            warnings.push_back(std::to_string(kept.size()) + " field" + (kept.size() == 1 ? "" : "s")
                               + " this program does not know, kept and written back: " + list);
        }
        return true;
    }

    bool Build::loadFile(const std::filesystem::path& file, BuildPart part, std::vector<std::string>& warnings,
                         std::string& error)
    {
        std::ifstream in(file, std::ios::binary);
        if (!in)
        {
            error = utf8Name(file) + ": cannot be read";
            return false;
        }
        std::ostringstream text;
        text << in.rdbuf();
        if (!load(text.str(), part, warnings, error))
        {
            error = utf8Name(file) + ": " + error;
            return false;
        }
        if (name.empty() && part == BuildPart::Whole)
            name = utf8Name(file.stem());
        return true;
    }

    bool Build::saveFile(const std::filesystem::path& file, BuildPart part, std::string& error) const
    {
        std::error_code ec;
        if (file.has_parent_path())
            std::filesystem::create_directories(file.parent_path(), ec);
        std::filesystem::path temporary = file;   // (a path's own +=: never through the narrow encoding)
        temporary += ".writing";
        {
            std::ofstream out(temporary, std::ios::binary);
            out << save(part);
            if (!out)
            {
                error = utf8Name(file) + ": cannot be written";
                return false;
            }
        }
        std::filesystem::rename(temporary, file, ec);
        if (ec)
        {
            error = utf8Name(file) + ": " + ec.message();
            return false;
        }
        return true;
    }

    std::vector<Build::Difference> Build::diff(const Build& a, const Build& b)
    {
        std::vector<Difference> out;
        const std::size_t n = std::min(a.values_.size(), b.values_.size());
        for (std::size_t i = 0; i < n; ++i)
            if (a.values_[i] != b.values_[i])
                out.push_back({a.fields_->all()[i].path, a.values_[i], b.values_[i]});
        return out;
    }

    std::uint64_t Build::hash() const
    {
        if (const std::uint64_t kept = keptHash_.get(); kept != 0)
            return kept;
        std::string text;
        char buffer[40];
        for (std::size_t i = 0; i < values_.size(); ++i)
        {
            if (values_[i].empty())
                continue;
            text += fields_->all()[i].path;
            for (const double x : values_[i])
            {
                std::snprintf(buffer, sizeof buffer, " %.17g", x);
                text += buffer;
            }
            text += '\n';
        }
        const std::uint64_t h = fnv1a(text);
        keptHash_.keep(h);              // (a hash of 0 would be worked out each time: right, only slower)
        return h;
    }

    // ---- presets ----------------------------------------------------------------------------------------------------

    std::vector<PresetEntry> Presets::list(const std::filesystem::path& shipped, const std::filesystem::path& user)
    {
        std::vector<PresetEntry> out;
        for (const bool isUser : {false, true})
        {
            const std::filesystem::path& dir = isUser ? user : shipped;
            std::vector<PresetEntry> here;
            std::error_code ec;
            if (dir.empty() || !std::filesystem::is_directory(dir, ec))
                continue;
            for (const auto& entry : std::filesystem::directory_iterator(dir, ec))
                if (entry.path().extension() == ".json")
                    here.push_back({utf8Name(entry.path().stem()), entry.path(), isUser});
            std::sort(here.begin(), here.end(), [](const PresetEntry& x, const PresetEntry& y) { return x.name < y.name; });
            out.insert(out.end(), here.begin(), here.end());
        }
        return out;
    }

    std::filesystem::path Presets::userDirectory()
    {
        if (const char* d = std::getenv("TEE_USER_DIR"); d != nullptr && *d != '\0')
            return d;
#if defined(_WIN32)
        if (const char* a = std::getenv("APPDATA"))
            return std::filesystem::path(a) / "TheEngineEngine" / "builds";
#elif defined(__APPLE__)
        if (const char* h = std::getenv("HOME"))
            return std::filesystem::path(h) / "Library" / "Application Support" / "TheEngineEngine" / "builds";
#else
        if (const char* x = std::getenv("XDG_DATA_HOME"); x != nullptr && *x != '\0')
            return std::filesystem::path(x) / "TheEngineEngine" / "builds";
        if (const char* h = std::getenv("HOME"))
            return std::filesystem::path(h) / ".local" / "share" / "TheEngineEngine" / "builds";
#endif
        return {};
    }
} // namespace tee
