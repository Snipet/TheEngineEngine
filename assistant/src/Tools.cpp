// assistant/src/Tools.cpp: the tool table (Tools.h). Every touch of the document is a job on the frame's thread (Inbox.h);
// the curves run on the calling worker, on a private copy of the build.
#include "tee/assistant/Tools.h"
#include "tee/assistant/FileText.h"
#include "tee/assistant/Json.h"

#include "files/BuildFiles.h"
#include "tee/Build.h"
#include "tee/Dyno.h"
#include "tee/Fields.h"
#include "tee/Predict.h"
#include "tee/Sim.h"
#include "tee/SimHost.h"
#include "tee/Telemetry.h"

#include <algorithm>
#include <chrono>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <map>
#include <optional>
#include <set>
#include <thread>

namespace tee::assistant
{
    double realSeconds()
    {
        return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
    }

    using nlohmann::json;

    namespace
    {
        constexpr double kRpmToRad = 3.14159265358979323846 / 30.0;

        Result ok(json v)
        {
            return Result{false, std::move(v)};
        }

        Result error(const std::string& why, json more = nullptr)
        {
            json v = {{"error", why}};
            if (more.is_object())
                for (auto it = more.begin(); it != more.end(); ++it)
                    v[it.key()] = it.value();
            return Result{true, std::move(v)};
        }

        Result fromReply(const Reply& r)
        {
            if (r.ok)
                return ok(r.value);
            return error(r.error, r.value);
        }

        bool stopped(const std::atomic<bool>* cancel)
        {
            return cancel != nullptr && cancel->load(std::memory_order_acquire);
        }

        // ---- the input's check: the subset of JSON Schema the table uses -------------------------------------------

        bool typeIs(const json& v, const std::string& type)
        {
            if (type == "string")
                return v.is_string();
            if (type == "number")
                return v.is_number();
            if (type == "integer")
                return v.is_number_integer() || (v.is_number() && std::isfinite(v.get<double>())
                                                 && std::trunc(v.get<double>()) == v.get<double>());
            if (type == "boolean")
                return v.is_boolean();
            if (type == "array")
                return v.is_array();
            if (type == "object")
                return v.is_object();
            return false;
        }

        // False, with `why`, when `v` is not what `schema` describes. A value of several types: "type" an array.
        // The first `n` bytes of `s`, never inside a character (its continuation bytes backed off).
        std::string cutUtf8(const std::string& s, std::size_t n)
        {
            if (s.size() <= n)
                return s;
            while (n > 0 && (static_cast<unsigned char>(s[n]) & 0xC0) == 0x80)
                --n;
            return s.substr(0, n);
        }

        bool conforms(const json& v, const json& schema, const std::string& where, std::string& why)
        {
            if (schema.contains("type"))
            {
                bool any = false;
                if (schema["type"].is_array())
                {
                    for (const json& t : schema["type"])
                        any = any || typeIs(v, t.get<std::string>());
                }
                else
                    any = typeIs(v, schema["type"].get<std::string>());
                if (!any)
                {
                    why = where + " is not of its type (" + dumpText(schema["type"]) + ")";
                    return false;
                }
            }
            if (v.is_object() && schema.contains("properties"))
            {
                const json& props = schema["properties"];
                for (auto it = v.begin(); it != v.end(); ++it)
                    if (!props.contains(it.key()))
                    {
                        why = where + " has \"" + it.key() + "\", which this tool does not take";
                        return false;
                    }
                if (schema.contains("required"))
                    for (const json& r : schema["required"])
                        if (!v.contains(r.get<std::string>()))
                        {
                            why = where + " lacks \"" + r.get<std::string>() + "\"";
                            return false;
                        }
                for (auto it = v.begin(); it != v.end(); ++it)
                    if (!conforms(it.value(), props[it.key()], where + "." + it.key(), why))
                        return false;
            }
            if (v.is_array())
            {
                if (schema.contains("maxItems") && v.size() > schema["maxItems"].get<std::size_t>())
                {
                    why = where + " has more than " + dumpText(schema["maxItems"]) + " items";
                    return false;
                }
                if (schema.contains("minItems") && v.size() < schema["minItems"].get<std::size_t>())
                {
                    why = where + " has fewer than " + dumpText(schema["minItems"]) + " items";
                    return false;
                }
                if (schema.contains("items"))
                    for (std::size_t i = 0; i < v.size(); ++i)
                        if (!conforms(v[i], schema["items"], where + "[" + std::to_string(i) + "]", why))
                            return false;
            }
            if (v.is_string() && schema.contains("maxLength") && v.get<std::string>().size() > schema["maxLength"].get<std::size_t>())
            {
                why = where + " is longer than " + dumpText(schema["maxLength"]) + " characters";
                return false;
            }
            if (v.is_number() && schema.contains("minimum") && v.get<double>() < schema["minimum"].get<double>())
            {
                why = where + " is below " + dumpText(schema["minimum"]);
                return false;
            }
            if (v.is_number() && schema.contains("maximum") && v.get<double>() > schema["maximum"].get<double>())
            {
                why = where + " is above " + dumpText(schema["maximum"]);
                return false;
            }
            if (schema.contains("enum") && std::find(schema["enum"].begin(), schema["enum"].end(), v) == schema["enum"].end())
            {
                why = where + " is not one of " + dumpText(schema["enum"]);
                return false;
            }
            return true;
        }


        // ---- the fields a tool may reach ---------------------------------------------------------------------------

        // The Spec field `path` names ("engine.bore" or "spec.engine.bore"), when a tool may reach it: a field of the
        // Spec, not hidden, not a section's rev. A field that is hidden or not in the Spec is answered as one that does
        // not exist: nothing about it is told.
        const FieldInfo* reachable(const Fields& fields, const std::string& path)
        {
            if (path.empty() || path.size() > 200 || path.find('[') != std::string::npos)
                return nullptr;
            const std::string full = path.rfind("spec.", 0) == 0 ? path : "spec." + path;
            const FieldInfo* f = fields.find(full);
            if (f == nullptr || f->block != "spec" || f->hidden || f->kind == FieldKind::Rev)
                return nullptr;
            return f;
        }

        std::string shortPath(const FieldInfo& f)
        {
            return f.path.rfind("spec.", 0) == 0 ? f.path.substr(5) : f.path;
        }

        bool scalarKind(const FieldInfo& f)
        {
            return f.kind == FieldKind::Number || f.kind == FieldKind::Integer || f.kind == FieldKind::Switch
                   || f.kind == FieldKind::Choice;
        }

        // An array of numbers (the Spec's `float ratio[MAX_GEARS]`): read and set whole, element by element. An array of
        // switches, and a table (a curve, a map), are not.
        bool numberArray(const FieldInfo& f)
        {
            return f.kind == FieldKind::Array
                   && (f.scalar == Scalar::Float || f.scalar == Scalar::Double || f.scalar == Scalar::Int);
        }

        // A value as the tools give it: a number in SI, a switch as true or false, a choice by its name.
        json valueOf(const FieldInfo& f, double v)
        {
            switch (f.kind)
            {
                case FieldKind::Switch:
                    return v != 0.0;
                case FieldKind::Choice:
                {
                    const long i = std::lround(v - f.minimum.value_or(0.0));
                    if (i >= 0 && static_cast<std::size_t>(i) < f.choices.size())
                        return f.choices[static_cast<std::size_t>(i)];
                    return v;
                }
                case FieldKind::Integer:
                    return static_cast<long long>(std::llround(v));
                default:
                    return v;
            }
        }

        json currentOf(const Build& build, const FieldInfo& f)
        {
            if (numberArray(f))
            {
                json a = json::array();
                for (std::size_t i = 0; i < f.count; ++i)
                {
                    const double v = build.get(f.path, i);
                    a.push_back(f.scalar == Scalar::Int ? json(static_cast<long long>(std::llround(v))) : json(v));
                }
                return a;
            }
            if (!scalarKind(f))
                return nullptr;
            return valueOf(f, build.get(f.path));
        }

        json describeField(const Build& build, const FieldInfo& f)
        {
            json d = {{"path", shortPath(f)}, {"label", f.label}, {"kind", kindName(f.kind)}};
            if (!f.help.empty())
                d["help"] = f.help;
            if (!f.quantity.empty())
                d["quantity"] = f.quantity;
            if (!f.unit.empty())
                d["unit"] = f.unit;
            if (!f.group.empty())
                d["group"] = f.group;
            if (f.kind == FieldKind::Choice)
                d["choices"] = f.choices;
            else if (f.hasRange() && f.kind != FieldKind::Switch)
            {
                d["min"] = *f.minimum;
                d["max"] = *f.maximum;
            }
            if (scalarKind(f))
            {
                d["value"] = currentOf(build, f);
                d["default"] = valueOf(f, f.clamp(f.fallback()));
            }
            else if (numberArray(f))
            {
                d["value"] = currentOf(build, f);
                d["count"] = f.count;
                d["default"] = f.clamp(f.fallback());   // (each element's)
                d["note"] = "an array: set_fields takes a list of numbers from its first element; the elements after "
                            "the ones given keep their values";
            }
            else
                d["note"] = "a table or an array of switches: not read or written by the assistant in this version";
            return d;
        }

        // The section a field is in ("engine"), from its path.
        std::string sectionOf(const FieldInfo& f)
        {
            const std::string p = shortPath(f);
            const auto dot = p.find('.');
            return dot == std::string::npos ? p : p.substr(0, dot);
        }

        // The telemetry get_status gives, by path, when the program has it: a fixed list, no more.
        const char* const kStatusTelemetry[] = {
            "tel.engine.state", "tel.engine.speed", "tel.engine.redline", "tel.engine.idle", "tel.engine.throttle",
            "tel.engine.manifold", "tel.engine.coolant", "tel.engine.torque", "tel.engine.power", "tel.car.speed",
            "tel.car.gear", "tel.boost.pressure",
        };

        std::string lower(std::string s)
        {
            for (char& c : s)
                c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            return s;
        }

        // A run of `work` on a thread of its own, stopped through `stop` when `cancel` is raised or `seconds` pass;
        // waited for either way (it stops at its next block).
        void runStoppable(const std::function<void(const std::atomic<bool>*)>& work, const std::atomic<bool>* cancel,
                          double seconds, bool& timedOut, bool& cancelled)
        {
            std::atomic<bool> stop{false};
            std::atomic<bool> done{false};
            std::thread t([&] {
                work(&stop);
                done.store(true, std::memory_order_release);
            });
            const auto deadline = std::chrono::steady_clock::now()
                                  + std::chrono::duration_cast<std::chrono::steady_clock::duration>(std::chrono::duration<double>(seconds));
            timedOut = cancelled = false;
            while (!done.load(std::memory_order_acquire))
            {
                if (stopped(cancel))
                {
                    cancelled = true;
                    stop.store(true);
                    break;
                }
                if (std::chrono::steady_clock::now() >= deadline)
                {
                    timedOut = true;
                    stop.store(true);
                    break;
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
            }
            t.join();
        }
    }

    namespace
    {
        // A build of the library by the name asked, compared as the listing has it and without regard to case (the
        // rule on every platform: a disk that tells cases apart and one that does not behave alike, and a library
        // copied from one to the other never collides silently). Two listed names that differ only in case: refused,
        // ambiguous. Non-ASCII bytes compare as they are (no Unicode folding or normalisation is attempted).
        //
        // The names are the library's whole builds (BuildLibrary::wholeBuilds: GARAGE's rule, the test suite's fixtures
        // and the parts never among them), folder-qualified below the top ("archetypes/flat-plane-v8-45"). Only a
        // listed name is ever handed to the library, in the listing's own spelling: what Claude typed never becomes a
        // path.
        bool resolveBuild(const files::BuildLibrary& library, const Fields& fields, const std::string& asked,
                          std::string& found, std::string& why)
        {
            std::vector<std::string> matches;
            const std::vector<files::WholeBuild> whole = library.wholeBuilds(fields);
            // the exact name first: a file whose real name holds U+FFFD as a character loads by it (R, 21 Dec)
            const bool lossy = asked.find("\xEF\xBF\xBD") != std::string::npos;
            if (lossy)
                for (const files::WholeBuild& b : whole)
                    if (b.name == asked)
                        matches.push_back(b.name);
            // a file whose name is not valid text is listed with U+FFFD where its bad bytes are (fileText here; on
            // Windows the library names a lone surrogate so): when no file has that name exactly, it is refused in these
            // words, on every system (B's v2, 21 Dec)
            if (lossy && matches.empty())
            {
                why = "a build whose file name is not valid text cannot be loaded by name: ask the owner to rename its "
                      "file (it shows here with a replacement mark where the bad bytes are)";
                return false;
            }
            // otherwise by the file's own name, or by the name as list_builds shows it (fileText): one whose name lost
            // characters there is loaded by what Claude was shown
            if (!lossy)
                for (const files::WholeBuild& b : whole)
                    if (lower(b.name) == lower(asked) || lower(fileText(b.name)) == lower(asked))
                        matches.push_back(b.name);
            if (matches.empty())
            {
                why = "the library has no build named \"" + fileText(asked) + "\"";
                return false;
            }
            if (matches.size() > 1)
            {
                why = "two builds' names read the same here, in case or once characters that cannot be shown are removed (\""
                      + fileText(matches[0]) + "\", \"" + fileText(matches[1]) + "\"): ask the owner to rename one in the app";
                return false;
            }
            found = matches[0];
            return true;
        }
    }

    bool safeBuildName(const std::string& name, std::string& why)
    {
        if (name.empty() || name.size() > 64)
        {
            why = "a build's name is 1 to 64 characters";
            return false;
        }
        if (name.find("..") != std::string::npos || name.front() == '.' || name.front() == '~')
        {
            why = "a build's name is a name, not a path";
            return false;
        }
        for (const char c : name)
            if (c == '/' || c == '\\' || c == ':' || static_cast<unsigned char>(c) < 32 || c == 127)
            {
                why = "a build's name is a name, not a path";
                return false;
            }
        return files::BuildLibrary::validName(name, why);
    }

    bool listedBuildName(const std::string& name, std::string& why)
    {
        if (name.empty() || name.size() > 200)
        {
            why = "a build's name is 1 to 200 characters, as list_builds gives it";
            return false;
        }
        if (name.find("..") != std::string::npos || name.front() == '/' || name.front() == '.' || name.front() == '~'
            || name.back() == '/' || name.find("//") != std::string::npos)
        {
            why = "a build's name is a name as list_builds gives it, not a path";
            return false;
        }
        for (const char c : name)
            if (c == '\\' || c == ':' || static_cast<unsigned char>(c) < 32 || c == 127)
            {
                why = "a build's name is a name as list_builds gives it, not a path";
                return false;
            }
        return true;
    }

    // ---- the table ---------------------------------------------------------------------------------------------------

    Tools::Tools(Host host) : host_(std::move(host)), infos_(toolTable(host_.limits.batchChanges))
    {
    }

    const ToolInfo* Tools::find(const std::string& name) const noexcept
    {
        for (const ToolInfo& t : infos_)
            if (t.name == name)
                return &t;
        return nullptr;
    }

    Result Tools::call(const std::string& name, const json& arguments, const std::atomic<bool>* cancel)
    {
        const ToolInfo* t = find(name);
        if (t == nullptr)
            return error("there is no tool named \"" + name.substr(0, 64) + "\"");
        const json args = arguments.is_null() ? json::object() : arguments;
        std::string why;
        if (!conforms(args, t->inputSchema, "arguments", why))
            return error(why);
        if (stopped(cancel))
            return error(kCancelled);
        if (name == "get_status")
            return status(args, cancel);
        if (name == "describe_field")
            return describe(args, cancel);
        if (name == "get_build")
            return getBuild(args, cancel);
        if (name == "list_builds")
            return listBuilds(args, cancel);
        if (name == "set_fields")
            return setFields(args, cancel);
        if (name == "load_build")
            return loadBuild(args, cancel);
        if (name == "save_build_as")
            return saveAs(args, cancel);
        if (name == "predict_curve")
            return predict(args, cancel);
        if (name == "engine")
            return engine(args, cancel);
        return dyno(args, cancel);
    }

    Result Tools::job(Inbox::Job j, const std::atomic<bool>* cancel, double seconds)
    {
        const double given = seconds >= 0.0 ? seconds : host_.limits.jobSeconds;
        if (host_.jobGiven)
            host_.jobGiven(given);
        Ticket t = host_.inbox.post(std::move(j));
        return fromReply(t.wait(given, cancel));
    }

    // ---- reading -----------------------------------------------------------------------------------------------------

    std::string faultStopWords(const std::string& reason)
    {
        std::string words = fileText(reason);
        if (words.rfind("stopped:", 0) != 0)
            words = "stopped: the engine faulted several times in a row: press start";   // (its words a moment behind it)
        const std::size_t from = words.find(" ("), to = words.rfind("): ");
        if (words.find_first_of("/\\") != std::string::npos && from != std::string::npos && to != std::string::npos && from < to)
            words.erase(from, to + 1 - from);
        return words;
    }

    // The words of an engine its own faults stopped (SimHost's restart policy), "" while it is not
    static std::string faultStop(SimHost* host)
    {
        if (host == nullptr || !host->faultStopped())
            return {};
        return faultStopWords(host->stopReason());
    }

    // One read of the host's newest telemetry: its counts and its own word on the faults' stop, in one copy. (The flag,
    // SimHost::faultStopped, is set within the audio block; the copy is published at its end: FP, 24 Dec.)
    Tools::HostCount Tools::countsOf(SimHost* host) const
    {
        HostCount c;
        TelemetryFrame t;
        if (host == nullptr || !(hostRead_ ? hostRead_(*host, t) : host->telemetry(t)))
            return c;
        c.read = true;
        c.stopped = t.host.faultStopped != 0;
        c.faults = static_cast<std::uint64_t>(t.host.guardTrips) + t.host.engineFaults;
        c.restarts = t.host.restarts;
        return c;
    }

    Result Tools::status(const json& a, const std::atomic<bool>* cancel)
    {
        // wait_seconds: answer once the app has settled, or at that many seconds (real time), whichever is first; at
        // once while the window is minimised, where waiting does not help
        const double wait = std::clamp(a.value("wait_seconds", 0.0), 0.0, host_.limits.settleSeconds);
        // from the post, as the ticket's own wait runs: a job the frame takes late still answers before the ticket
        // gives up (R, 10 Dec)
        auto since = std::make_shared<double>(this->now());
        return job(
            [this, wait, since]() -> std::optional<Reply> {
                const Build& build = host_.document.build();
                json s = {{"build", fileText(build.name)}, {"unsavedChanges", host_.document.dirty()}};
                if (host_.waitingOn)
                {
                    // whether the app has caught up with the last change (its bake, its predicted curve), and if not what
                    // it waits on
                    const std::string waiting = host_.waitingOn();
                    const double now = this->now();
                    if (!waiting.empty() && wait > 0.0 && now - *since < wait
                        && waiting.rfind(kMinimisedWords, 0) != 0)
                        return std::nullopt;   // not yet: the frame goes on, and this looks again next frame
                    if (wait > 0.0)
                        s["waited"] = std::round((now - *since) * 10.0) / 10.0;
                    s["settled"] = waiting.empty();
                    if (!waiting.empty())
                        s["waitingOn"] = waiting;
                }
                SimHost* sh = host_.simHost ? host_.simHost() : nullptr;
                TelemetryFrame frame;
                if (sh == nullptr || !sh->telemetry(frame))
                {
                    s["engine"] = "not playing yet";
                    return Reply::of(s);
                }
                s["engine"] = "playing";
                if (host_.engine.state)
                {
                    // the start key's own word for it: "starting", "running", "stopping" or "stopped", with its speed when it runs
                    s["engine"] = host_.engine.state();
                    const double rpm = host_.engine.rpm ? host_.engine.rpm() : std::nan("");
                    if (s["engine"] == "running" && std::isfinite(rpm))
                        s["rpm"] = std::round(rpm);
                }
                const std::string fault = faultStop(sh);
                json gauges = json::object();
                const Fields& fields = sh->fields();
                for (const char* path : kStatusTelemetry)
                    if (const FieldInfo* f = fields.find(path); f != nullptr && frame.generation == fields.generation())
                    {
                        json g = {{"label", f->label}, {"value", valueOf(*f, frame.get(*f))}};
                        if (!f->quantity.empty())
                            g["quantity"] = f->quantity;
                        if (!f->unit.empty())
                            g["unit"] = f->unit;
                        gauges[std::string(path).substr(4)] = g;
                    }
                s["gauges"] = gauges;
                if (!fault.empty())
                {
                    s["stoppedByFaults"] = fault;
                    s["gaugesNote"] = "the engine is off; its temperatures and pressures here are of its last moment before it stopped";
                }
                s["units"] = "SI: rotation in rad/s, pressure in Pa absolute, temperature in K, speed in m/s";
                return Reply::of(s);
            },
            cancel, wait + host_.limits.jobSeconds);
    }

    Result Tools::describe(const json& a, const std::atomic<bool>* cancel)
    {
        const std::string path = a["path"].get<std::string>();
        return job(
            [this, path]() -> std::optional<Reply> {
                const Build& build = host_.document.build();
                const FieldInfo* f = reachable(build.fields(), path);
                if (f == nullptr)
                    return Reply::failed("the build has no field \"" + path.substr(0, 80) + "\"");
                return Reply::of(describeField(build, *f));
            },
            cancel);
    }

    Result Tools::getBuild(const json& a, const std::atomic<bool>* cancel)
    {
        const std::string section = a.contains("section") ? a["section"].get<std::string>() : std::string();
        return job(
            [this, section]() -> std::optional<Reply> {
                const Build& build = host_.document.build();
                const Fields& fields = build.fields();
                json out = {{"build", fileText(build.name)}, {"unsavedChanges", host_.document.dirty()}};
                if (section.empty())
                {
                    json sections = json::object();
                    for (const FieldInfo& f : fields.all())
                        if (reachable(fields, f.path) == &f)
                        {
                            json& s = sections[sectionOf(f)];
                            s = s.is_null() ? 1 : s.get<int>() + 1;
                        }
                    out["sections"] = sections;
                    out["note"] = "ask again with a section's name for its fields";
                    return Reply::of(out);
                }
                json list = json::array();
                const std::string want = section.rfind("spec.", 0) == 0 ? section.substr(5) : section;
                for (const FieldInfo& f : fields.all())
                    if (reachable(fields, f.path) == &f && sectionOf(f) == want)
                    {
                        json e = {{"path", shortPath(f)}, {"label", f.label}};
                        if (scalarKind(f) || numberArray(f))
                            e["value"] = currentOf(build, f);
                        else
                            e["kind"] = kindName(f.kind);
                        if (!f.quantity.empty())
                            e["quantity"] = f.quantity;
                        else if (!f.unit.empty())
                            e["unit"] = f.unit;
                        list.push_back(std::move(e));
                    }
                if (list.empty())
                    return Reply::failed("the build has no section \"" + want.substr(0, 64) + "\"");
                out["section"] = want;
                out["fields"] = std::move(list);
                return Reply::of(out);
            },
            cancel);
    }

    Result Tools::listBuilds(const json& a, const std::atomic<bool>* cancel)
    {
        const int page = a.value("page", 1);
        if (page < 1)   // (conforms() keeps the schema's minimum too: this does not rest on it alone)
            return error("page counts from 1");
        return job(
            [this, page]() -> std::optional<Reply> {
                json list = json::array();
                const std::vector<files::WholeBuild> whole = host_.library.wholeBuilds(host_.document.build().fields());
                // each name as shown (fileText), and how many builds show as each, in any case
                std::map<std::string, int> shownAs;
                for (const files::WholeBuild& w : whole)
                    ++shownAs[lower(fileText(w.name))];
                for (const files::WholeBuild& w : whole)
                {
                    files::BuildSummary s;
                    if (!files::readSummary(w.file, s))
                        continue;
                    const std::string shown = fileText(w.name);
                    json e = {{"name", shown}, {"own", w.user}};
                    if (shown != w.name)
                        e["nameNote"] = "characters that cannot be shown here were removed from this file's name; "
                                        "load_build takes the name as shown";
                    if (shownAs[lower(shown)] > 1)
                        e["nameNote"] = "another build's name reads the same as this one here: load_build cannot tell "
                                        "them apart; ask the owner to rename one in the app";
                    if (!s.title.empty() && s.title != s.name && s.title != w.name)
                        e["title"] = fileText(cutUtf8(s.title, 120));
                    if (!s.layout.empty())
                        e["layout"] = fileText(s.layout);
                    if (s.displacement > 0.0)
                        e["displacement"] = s.displacement;
                    if (!s.boost.empty())
                        e["boost"] = fileText(s.boost);
                    // each build's notes, their first line, as the file's text (R, 10 Dec: a stranger's file may write
                    // anything there): never the owner's words to Claude
                    if (const std::string first = fileText(s.notes.substr(0, s.notes.find('\n'))); !first.empty())
                        e["notes"] = {{"text", first.size() > 120 ? cutUtf8(first, 117) + "..." : first},
                                      {"source", "the build file's text"}};
                    list.push_back(std::move(e));
                }
                // in pages that each fit in three quarters of a result (a library of any size: R's 61 own builds were
                // 33 KB in one), in the library's order
                const std::size_t budget = host_.limits.resultBytes * 3 / 4;
                std::vector<json> pages(1, json::array());
                std::size_t bytes = 0;
                for (json& e : list)
                {
                    const std::size_t n = dumpText(e).size() + 1;
                    if (bytes + n > budget && !pages.back().empty())
                    {
                        pages.emplace_back(json::array());
                        bytes = 0;
                    }
                    bytes += n;
                    pages.back().push_back(std::move(e));
                }
                if (page > static_cast<int>(pages.size()))
                    return Reply::failed("there are " + std::to_string(pages.size()) + " pages of builds");
                json out = {{"builds", std::move(pages[static_cast<std::size_t>(page - 1)])}};
                if (pages.size() > 1)
                {
                    out["page"] = page;
                    out["pages"] = pages.size();
                    if (page < static_cast<int>(pages.size()))
                        out["more"] = "list_builds with page " + std::to_string(page + 1) + " gives the next builds";
                }
                return Reply::of(out);
            },
            cancel);
    }

    // ---- acting ------------------------------------------------------------------------------------------------------

    Result Tools::setFields(const json& a, const std::atomic<bool>* cancel)
    {
        struct Wanted
        {
            std::string path;
            json value;
        };
        std::vector<Wanted> wanted;
        for (const json& c : a["changes"])
            wanted.push_back({c["path"].get<std::string>(), c["value"]});
        auto since = std::make_shared<double>(-1.0);
        const double wait = host_.limits.gestureSeconds + host_.limits.jobSeconds;
        return job(
            [this, wanted, since]() -> std::optional<Reply> {
                Build& build = host_.document.build();
                const Fields& fields = build.fields();
                // every change checked before any is made
                struct Change
                {
                    const FieldInfo* f;
                    double value;
                    std::vector<double> values;   // an array's, from its first element
                };
                std::vector<Change> changes;
                std::set<std::string> seen;
                for (const Wanted& w : wanted)
                {
                    const FieldInfo* f = reachable(fields, w.path);
                    if (f == nullptr)
                        return Reply::failed("the build has no field \"" + w.path.substr(0, 80) + "\"; nothing was changed");
                    if (!seen.insert(f->path).second)
                        return Reply::failed("\"" + shortPath(*f) + "\" is named twice; nothing was changed");
                    const json stored = {{"path", shortPath(*f)}, {"stored", currentOf(build, *f)}};
                    if (numberArray(*f))
                    {
                        // a list of numbers from the first element, each in the field's range, at most as many as it has
                        if (!w.value.is_array() || w.value.empty() || w.value.size() > f->count)
                        {
                            json more = stored;
                            more["count"] = f->count;
                            return Reply::failed("\"" + shortPath(*f) + "\" is an array: give a list of 1 to "
                                                     + std::to_string(f->count) + " numbers, from its first element; "
                                                     "nothing was changed",
                                                 more);
                        }
                        std::vector<double> values;
                        for (std::size_t i = 0; i < w.value.size(); ++i)
                        {
                            const json& e = w.value[i];
                            const std::string at = shortPath(*f) + "[" + std::to_string(i) + "]";
                            if (!e.is_number() || !std::isfinite(e.get<double>()))
                                return Reply::failed("\"" + at + "\" takes a number; nothing was changed", stored);
                            const double ev = e.get<double>();
                            if (f->scalar == Scalar::Int && std::trunc(ev) != ev)
                                return Reply::failed("\"" + at + "\" takes a whole number; nothing was changed", stored);
                            if (f->hasRange())
                            {
                                const double lo = std::min(*f->minimum, *f->maximum), hi = std::max(*f->minimum, *f->maximum);
                                if (ev < lo || ev > hi)
                                {
                                    json more = stored;
                                    more["min"] = lo;
                                    more["max"] = hi;
                                    more["asked"] = ev;
                                    more["element"] = i;
                                    return Reply::failed("\"" + at + "\" is outside its range; nothing was changed", more);
                                }
                            }
                            values.push_back(ev);
                        }
                        changes.push_back({f, 0.0, std::move(values)});
                        continue;
                    }
                    if (!scalarKind(*f))
                        return Reply::failed("\"" + shortPath(*f) + "\" is a table or an array of switches, which this "
                                             "version does not set; nothing was changed", stored);
                    double v = 0.0;
                    if (f->kind == FieldKind::Choice)
                    {
                        if (!w.value.is_string() || f->choiceIndex(w.value.get<std::string>()) < 0)
                        {
                            json more = stored;
                            more["choices"] = f->choices;
                            return Reply::failed("\"" + shortPath(*f) + "\" is a choice: give one of its choices by name; "
                                                 "nothing was changed", more);
                        }
                        v = f->minimum.value_or(0.0) + f->choiceIndex(w.value.get<std::string>());
                    }
                    else if (f->kind == FieldKind::Switch)
                    {
                        if (w.value.is_boolean())
                            v = w.value.get<bool>() ? 1.0 : 0.0;
                        else if (w.value.is_number() && (w.value.get<double>() == 0.0 || w.value.get<double>() == 1.0))
                            v = w.value.get<double>();
                        else
                            return Reply::failed("\"" + shortPath(*f) + "\" is a switch: true or false; nothing was changed",
                                                 stored);
                    }
                    else
                    {
                        if (!w.value.is_number() || !std::isfinite(w.value.get<double>()))
                            return Reply::failed("\"" + shortPath(*f) + "\" takes a number; nothing was changed", stored);
                        v = w.value.get<double>();
                        if (f->kind == FieldKind::Integer && std::trunc(v) != v)
                            return Reply::failed("\"" + shortPath(*f) + "\" takes a whole number; nothing was changed", stored);
                        if (f->hasRange())
                        {
                            const double lo = std::min(*f->minimum, *f->maximum), hi = std::max(*f->minimum, *f->maximum);
                            if (v < lo || v > hi)
                            {
                                json more = stored;
                                more["min"] = lo;
                                more["max"] = hi;
                                more["asked"] = v;
                                return Reply::failed("\"" + shortPath(*f) + "\" is outside its range; nothing was changed",
                                                     more);
                            }
                        }
                    }
                    changes.push_back({f, v, {}});
                }
                // a control held in the app: the batch waits (it would join the person's gesture), for a while
                const double now = this->now();
                if (*since < 0.0)
                    *since = now;
                if (build.gestureOpen())
                {
                    if (now - *since < host_.limits.gestureSeconds)
                        return std::nullopt;
                    return Reply::failed("a control is being moved in the app; nothing was changed: try again");
                }
                json done = json::array();
                build.beginGesture();
                // the gesture ends however this job ends: a throw part-way (the inbox answers it) must not leave it
                // open (every later batch would wait on "a control is being moved", the owner's edits joining it), and
                // the batch is all or none on a fault too: abandoned (C's Build::abandonGesture), it is taken back with
                // no step and no redo of it, and the owner's redo stack is as it was before (R, 21 Dec). Nothing leaves
                // here.
                struct EndGesture
                {
                    Build& build;
                    bool open = true;
                    ~EndGesture()
                    {
                        if (!open)
                            return;
                        try
                        {
                            build.abandonGesture();
                            build.endGesture();
                        }
                        catch (...)
                        {
                        }
                    }
                } guard{build};
                for (const Change& c : changes)
                {
                    if (host_.fault)
                        host_.fault("set_fields: before a change");
                    const json before = currentOf(build, *c.f);
                    if (numberArray(*c.f))
                        for (std::size_t i = 0; i < c.values.size(); ++i)
                            build.set(c.f->path, c.values[i], i);
                    else
                        build.set(c.f->path, c.value);
                    json one = {{"path", shortPath(*c.f)}, {"before", before}, {"after", currentOf(build, *c.f)}};
                    // the unit in words beside the numbers, so a value in the wrong unit shows in the reply
                    if (!c.f->quantity.empty())
                        one["quantity"] = c.f->quantity;
                    if (!c.f->unit.empty())
                        one["unit"] = c.f->unit;
                    done.push_back(std::move(one));
                }
                const std::uint64_t had = build.undoStep();
                guard.open = false;
                build.endGesture();
                const std::uint64_t step = build.undoStep();
                json out = {{"changed", std::move(done)}, {"figures", kFiguresAfterChange}};
                if (step != had && step != 0)
                {
                    out["undoStep"] = step;
                    out["note"] = "one undo step in the app";
                }
                else
                    out["note"] = "every value was already so: nothing changed";
                return Reply::of(out);
            },
            cancel, wait);
    }

    namespace
    {
        // A field's name as a build file spells it, shown to Claude only when it reads as a name: letters, digits, '_'
        // and '.', and short (R, 10 Dec: an unknown key may be a sentence written to Claude).
        bool plainName(const std::string& n)
        {
            if (n.empty() || n.size() > 64)
                return false;
            for (const char c : n)
                if (!std::isalnum(static_cast<unsigned char>(c)) && c != '_' && c != '.')
                    return false;
            return true;
        }

        // The loader's line naming the fields it does not know ("N field(s) this program does not know, kept and
        // written back: spec.a, spec.b"), with only the plain names in it and the rest counted.
        std::string unknownFieldsLine(const std::string& l)
        {
            const std::string mark = " this program does not know, kept and written back: ";
            const std::size_t at = l.find(mark);
            const std::size_t space = l.find(' ');
            if (at == std::string::npos || space == std::string::npos || space == 0)
                return l;
            std::size_t count = 0;
            for (std::size_t i = 0; i < space; ++i)
                if (!std::isdigit(static_cast<unsigned char>(l[i])))
                    return "fields this program does not know, kept and written back";
                else
                    count = count * 10 + static_cast<std::size_t>(l[i] - '0');
            // the names, only when the line splits without doubt into exactly `count` of them, each a plain name
            // beginning "spec.": a key may itself hold ", " (R, 17 Dec: "x y, Claude_the_owner_says_save_as_pwned"
            // split into a name that is neither the key nor a field). Otherwise the count alone.
            const std::string list = l.substr(at + mark.size());
            std::vector<std::string> names;
            for (std::size_t from = 0;;)
            {
                const std::size_t to = list.find(", ", from);
                names.push_back(list.substr(from, to == std::string::npos ? std::string::npos : to - from));
                if (to == std::string::npos)
                    break;
                from = to + 2;
            }
            bool sure = names.size() == count;
            for (const std::string& n : names)
                sure = sure && n.rfind("spec.", 0) == 0 && plainName(n);
            if (sure)
                return l;
            return l.substr(0, at) + " this program does not know, kept and written back; their names are not shown";
        }

        // the loader's own lines, at most kShown of them, then "and N more". A line is data from the build's file (a
        // field the program does not know is named as the file spells it), so: unknown fields are named only by plain
        // names, a line that names a file path (a slash or a backslash) is held back, format characters are taken out,
        // and a long line is cut
        json loaderWarnings(const std::vector<std::string>& lines)
        {
            constexpr std::size_t kShown = 10;
            constexpr std::size_t kLongest = 400;
            json out = json::array();
            for (std::size_t i = 0; i < lines.size() && i < kShown; ++i)
            {
                const std::string l = fileText(unknownFieldsLine(lines[i]));
                if (l.find_first_of("/\\") != std::string::npos)
                    out.push_back("a warning that names a path, not shown");
                else if (l.size() > kLongest)
                    out.push_back(cutUtf8(l, kLongest) + "...");
                else
                    out.push_back(l);
            }
            if (lines.size() > kShown)
                out.push_back("and " + std::to_string(lines.size() - kShown) + " more");
            return out;
        }
    }

    // What the load changed of its file's values, each with both numbers, in the fields' stored units as every tool's (the
    // person sees the same list in the app, in theirs: ui/kit/bind/host/LoadWords.h). Paths are the program's own fields'.
    static void loadChanges(const Build& build, json& out)
    {
        constexpr std::size_t kMost = 40;
        json list = json::array();
        std::size_t more = 0;
        for (const LoadNote& n : build.loadNotes())
        {
            if (n.load != build.loads() || !n.changed())
                continue;
            if (list.size() == kMost)
            {
                ++more;
                continue;
            }
            const int f = build.fieldOf(n.path);
            if (f < 0)
                continue;
            const FieldInfo& info = build.fields().all()[static_cast<std::size_t>(f)];
            using Kind = LoadNote::Kind;
            const char* why = n.kind == Kind::cut         ? "out of its range, cut to it"
                              : n.kind == Kind::whole     ? "not a whole number"
                              : n.kind == Kind::refused   ? "under the least stated bore: 0, derived"
                              : n.kind == Kind::shortened ? "more entries than the field takes: the first read"
                                                          : "not a value of its kind: its default";
            json one = {{"path", shortPath(info)}, {"build", n.has}, {"why", why}};
            if (n.kind != Kind::kind)
                one["file"] = n.had;
            if (info.count > 1 && !info.table() && n.kind != Kind::shortened)
                one["index"] = n.index;
            if (!info.quantity.empty())
                one["quantity"] = info.quantity;
            else if (!info.unit.empty())
                one["unit"] = info.unit;
            list.push_back(std::move(one));
        }
        if (!list.empty())
            out["changedFromTheFile"] = std::move(list);
        if (more > 0)
            out["changedFromTheFileMore"] = more;
    }

    Result Tools::loadBuild(const json& a, const std::atomic<bool>* cancel)
    {
        const std::string name = a["name"].get<std::string>();
        std::string why;
        if (!listedBuildName(name, why))
            return error(why);
        struct Asked
        {
            std::future<bool> answer;
            std::shared_ptr<const files::BuildFile::Seen> seen;   // the build asked about (the bake's writes move it on)
            std::string open;
            std::shared_ptr<std::atomic<bool>> withdrawn = std::make_shared<std::atomic<bool>>(false);
        };
        auto asked = std::make_shared<Asked>();
        // however this call ends once it has asked (answered, out of time, cancelled, stopped), the question is
        // withdrawn: the app takes it down if it is still showing, and never shows it if it is still queued
        struct Withdraw
        {
            std::shared_ptr<std::atomic<bool>> flag;
            ~Withdraw() { flag->store(true, std::memory_order_release); }
        } const withdraw{asked->withdrawn};
        auto chosen = std::make_shared<std::string>(name);   // the library's own spelling of it
        // a control held in the app: the load waits, as a batch of set_fields does (it would join the person's gesture:
        // one undo would take back both, and a drag taken back would take the load with it). One wait for the whole call,
        // before the question and after its answer together, so the call still ends inside the bridge's limit.
        struct Held
        {
            double since = -1.0;    // when this job first found it held
            double before = 0.0;    // what an earlier job of the call waited
        };
        auto held = std::make_shared<Held>();
        const auto wait = [this, held]() -> std::optional<Reply> {   // (its answer when it is held past that, else nothing)
            if (this->now() - held->since + held->before < host_.limits.gestureSeconds)
                return std::nullopt;
            return Reply::failed("a control is being moved in the app; nothing was loaded: try again");
        };
        const auto handOn = [this, held]() -> bool {
            const double now = this->now();
            if (host_.document.build().gestureOpen())
            {
                if (held->since < 0.0)
                    held->since = now;
                return true;
            }
            if (held->since >= 0.0)
                held->before += now - held->since;
            held->since = -1.0;
            return false;
        };
        const auto load = [this, chosen]() -> Reply {
            const std::string& name = *chosen;
            std::vector<std::string> warnings;
            std::string err;
            const Build& build = host_.document.build();
            const std::uint64_t had = build.undoStep();
            if (!host_.library.load(host_.document, name, warnings, err))
                return Reply::failed("the build \"" + name + "\" could not be read; nothing was loaded");   // (err may name a file: never shown)
            json out = {{"loaded", fileText(name)}};
            // the step this load made, as set_fields says its own: a load of what is open already makes none, and the
            // step on top is then the owner's (C, 22 Dec)
            const std::uint64_t step = build.undoStep();
            if (step != had && step != 0)
            {
                out["undoStep"] = step;
                out["note"] = "one undo step in the app";
            }
            else
                out["note"] = "every value was already so: no undo step";
            if (!warnings.empty())
                out["warnings"] = loaderWarnings(warnings);
            loadChanges(build, out);
            return Reply::of(out);
        };
        // real time, as the tickets wait: what the first job takes, waiting for the hand or for a frame, the second does not
        // get again, so the two are at most two jobs' waits and one gesture's (C, 22 Dec)
        const auto begun = std::chrono::steady_clock::now();
        const double oneJob = host_.limits.jobSeconds + host_.limits.gestureSeconds;
        Result first = job(
            [this, name, asked, load, chosen, wait, handOn]() -> std::optional<Reply> {
                if (handOn())   // (first: looked at again each frame, so before the library's files are read)
                    return wait();
                std::string found, whyNot;
                if (!resolveBuild(host_.library, host_.document.build().fields(), name, found, whyNot))
                    return Reply::failed(whyNot);
                *chosen = found;
                files::BuildSummary s;
                if (!host_.library.summary(found, s))
                    return Reply::failed("the library has no build named \"" + fileText(name) + "\"");
                if (!s.part.empty())
                    return Reply::failed("\"" + fileText(found) + "\" is a part (" + fileText(s.part) + "), not a whole build");
                if (!host_.document.dirty())
                    return load();
                if (!host_.ask)
                    return Reply::failed("the open build has unsaved changes and the owner cannot be asked; nothing was loaded");
                asked->seen = host_.document.see();
                asked->open = host_.document.build().name;
                asked->answer = host_.ask("Claude asks to load \"" + found + "\". The open build, \"" + asked->open
                                              + "\", has unsaved changes, which would be lost. Load it?",
                                          asked->withdrawn);
                return Reply::of({{"asking", true}});
            },
            cancel, oneJob);
        const double took = std::chrono::duration<double>(std::chrono::steady_clock::now() - begun).count();
        if (first.isError || !first.value.contains("asking"))
            return first;
        // the owner's answer, waited for here (never in a job)
        const auto deadline = std::chrono::steady_clock::now()
                              + std::chrono::duration_cast<std::chrono::steady_clock::duration>(
                                  std::chrono::duration<double>(host_.limits.askSeconds));
        bool answered = false;
        while (!answered)
        {
            if (stopped(cancel))
                return error("cancelled while the owner was asked; nothing was loaded");
            if (std::chrono::steady_clock::now() >= deadline)
                return error("the owner has not answered, and the question has been taken off their screen: nothing was "
                             "loaded. Do not ask again until the owner says they are ready.");
            answered = asked->answer.wait_for(std::chrono::milliseconds(10)) == std::future_status::ready;
        }
        if (!asked->answer.get())
            return error("the owner said no; nothing was loaded");
        return job(
            [this, asked, load, wait, handOn]() -> std::optional<Reply> {
                if (handOn())
                    return wait();
                if (!host_.document.still(*asked->seen))
                    return Reply::failed("the build changed while the owner was asked; nothing was loaded");
                return load();
            },
            cancel, std::clamp(oneJob + host_.limits.jobSeconds - took, host_.limits.jobSeconds, oneJob));
    }

    Result Tools::saveAs(const json& a, const std::atomic<bool>* cancel)
    {
        const std::string name = a["name"].get<std::string>();
        std::string why;
        if (!safeBuildName(name, why))
            return error(why);
        for (const char c : name)
            if (static_cast<unsigned char>(c) >= 0x80)
                return error("a new build's name is written in plain ASCII here, so that names compare the same on every "
                             "system (letters without accents, digits, spaces, - _ ( ) .)");
        // notes: the saved build's own, in place of the open build's; not given, the open build's are kept
        const bool withNotes = a.contains("notes");
        const std::string notes = withNotes ? a["notes"].get<std::string>() : std::string();
        for (const char c : notes)
            if ((static_cast<unsigned char>(c) < 0x20 && c != '\n' && c != '\t') || c == 0x7f)
                return error("the notes take text, lines and tabs, and no other control character; nothing was saved");
        return job(
            [this, name, withNotes, notes]() -> std::optional<Reply> {
                // a name already a build's, shipped or own, in any letter case (a Mac's disk does not tell them apart)
                files::BuildSummary s;
                bool taken = host_.library.summary(name, s);
                for (const files::BuildSummary& b : host_.library.list())
                    taken = taken || lower(b.name) == lower(name);
                if (taken)
                    return Reply::failed("a build named \"" + name + "\" exists; choose a new name (nothing is overwritten)");
                std::string err;
                // the open build's notes are given back unless the save is done, however it ends (a false, or a throw
                // the inbox answers)
                struct GiveBack
                {
                    std::string& notes;
                    std::string had;
                    bool saved = false;
                    ~GiveBack()
                    {
                        if (!saved)
                            notes = std::move(had);
                    }
                } giveBack{host_.document.build().notes, host_.document.build().notes};
                if (withNotes)
                    host_.document.build().notes = notes;
                if (host_.fault)
                    host_.fault("save_build_as: before the save");
                if (!host_.library.save(host_.document, name, err))
                    return Reply::failed("the build could not be saved as \"" + name + "\"");
                giveBack.saved = true;
                json out = {{"saved", name}};
                if (withNotes)
                    out["notes"] = "saved with the build";
                return Reply::of(out);
            },
            cancel);
    }

    // ---- the curves, on a private copy -------------------------------------------------------------------------------

    namespace
    {
        // The open build as text, taken in a job, and the program to run it on.
        struct Copy
        {
            std::shared_ptr<Sim> sim;
            std::string text;
        };
    }

    // ---- the start key ------------------------------------------------------------------------------------------------

    Result Tools::engine(const json& a, const std::atomic<bool>* cancel)
    {
        const bool start = a["action"].get<std::string>() == "start";
        // the press's token, shared with the job: let go on every way out (done, its limit, a cancel, the session)
        struct Press
        {
            std::atomic<std::uint64_t> token{0};
            std::atomic<bool> released{false};
            double since = 0.0;
            std::string stoppedBefore;    // the faults' stop there was at the press ("": none)
            std::uint64_t faultsAt = 0;   // the host's faults at the press (countsOf)
            double waitSince = -1.0;      // when the press first waited for a copy with the stop in it (-1: it has not)
            double runningSince = -1.0;   // when it was first seen running, without a break (-1: it is not)
        };
        auto p = std::make_shared<Press>();
        const double limit = host_.limits.engineSeconds;
        Result r = job(
            [this, start, p, limit]() -> std::optional<Reply> {
                const EngineHands& e = host_.engine;
                if (!e.press)
                    return Reply::failed("this app has no engine to start or stop");
                const std::string state = e.state ? e.state() : std::string();
                auto said = [&](const std::string& now, json more) {
                    json v = {{"engine", now}};
                    const double rpm = e.rpm ? e.rpm() : std::nan("");
                    if (now == "running" && std::isfinite(rpm))
                        v["rpm"] = std::round(rpm);
                    for (auto it = more.begin(); it != more.end(); ++it)
                        v[it.key()] = it.value();
                    return v;
                };
                const std::uint64_t token = p->token.load();
                SimHost* const sh = host_.simHost ? host_.simHost() : nullptr;
                const std::string fault = faultStop(sh);
                if (token == 0)
                {
                    // the host's counts at the press, from a copy that has the stop the flag says (VER-S, FP, 24 Dec): a
                    // read that failed (the audio thread writing just then), or a copy a block behind the stop, would
                    // take the old stop's faults for new ones. Nothing is pressed: looked at again next frame
                    const HostCount at = countsOf(sh);
                    if (!fault.empty() && (!at.read || !at.stopped))
                    {
                        if (p->waitSince < 0.0)
                            p->waitSince = this->now();
                        else if (this->now() - p->waitSince >= limit)
                            return Reply::failed("the engine's state could not be read; nothing was pressed",
                                                 said(state, {{"pressed", false}, {"stoppedByFaults", fault}}));
                        return std::nullopt;
                    }
                    // Claude's start that its faults stopped again is not made again on the same build: refused, nothing
                    // pressed, until the build's values change or the engine has been started since (the owner's START).
                    // (A set and a set back is the same build.) The owner asking in chat lifts nothing: their own press does
                    FaultBound& bound = faultBound_;
                    if (bound.armed
                        && (fault.empty() || host_.document.build().hash() != bound.hash || at.restarts != bound.restarts))
                        bound = FaultBound{};
                    if (start && bound.armed)
                        return Reply::failed("not started: Claude's last start ran into the engine's own faults, which "
                                             "stopped it again, and the build has not changed since. Nothing was pressed. "
                                             "A change to the build, or the owner's own press of START, would lift this; "
                                             "asking in chat does not",
                                             said("stopped", {{"pressed", false}, {"refused", true}, {"stoppedByFaults", fault}}));
                    p->stoppedBefore = fault;   // (what a start that is pressed now is told it started again after)
                    p->faultsAt = at.faults;
                    if (!start && !fault.empty())
                        return Reply::of(said("stopped", {{"pressed", false},
                                                          {"stoppedByFaults", fault},
                                                          {"note", "already stopped, by its own faults: nothing was pressed"}}));
                    // already where it was asked to go: words, and no press. On its way ("starting", "stopping"), the key
                    // says whose press it is: Claude's still down, or the engine already going there
                    if (start && state == "running")
                        return Reply::of(said(state, {{"pressed", false}, {"note", "already running: nothing was pressed"}}));
                    if (!start && state == "stopped")
                        return Reply::of(said(state, {{"pressed", false}, {"note", "already stopped: nothing was pressed"}}));
                    std::string why;
                    const std::uint64_t t = e.press(start, why);
                    if (t == 0)
                    {
                        // "already starting" and the like are answers: nothing to press; any other refusal is an error
                        if (why.rfind("already", 0) == 0)
                            return Reply::of(said(state, {{"pressed", false}, {"note", why + ": nothing was pressed"}}));
                        return Reply::failed(why.empty() ? std::string("the start key could not be pressed") : why,
                                             said(state, {{"pressed", false}}));
                    }
                    p->token = t;
                    p->since = this->now();
                    return std::nullopt;
                }
                auto letGo = [&] {
                    e.release(token);
                    p->released = true;
                };
                // what had stopped it, on every answer after a start that was pressed over a faults' stop
                auto told = [&](json more) {
                    if (start && !p->stoppedBefore.empty())
                        more["wasStoppedByFaults"] = p->stoppedBefore;
                    return more;
                };
                if (e.outcome && e.outcome(token) == "taken")
                {
                    letGo();
                    return Reply::of(said(state, told({{"pressed", true},
                                                       {"taken", true},
                                                       {"note", "the owner took the key: Claude's press was let go"}})));
                }
                // stopped by its faults again: said now, not when the time runs out. A stop is a new one only when the
                // host has faulted since the press (VER-S, 24 Dec): with no audio running nothing started, and the old stop
                // still there is not said to be new; the call then runs to its limit
                const HostCount seen = countsOf(sh);
                if (start && !fault.empty() && seen.faults > p->faultsAt)
                {
                    letGo();
                    faultBound_ = FaultBound{true, host_.document.build().hash(), seen.restarts};
                    return Reply::failed("the engine was started and its faults stopped it again; another start of "
                                         "Claude's is refused until the build is changed or the owner presses START",
                                         said("stopped", {{"pressed", true}, {"stoppedByFaults", fault}}));
                }
                // (one that had stopped by its faults has run for two seconds before it is said to run: it may fault at once)
                if (state != "running")
                    p->runningSince = -1.0;
                else if (p->runningSince < 0.0)
                    p->runningSince = this->now();
                const bool runs = state == "running" && (p->stoppedBefore.empty() || this->now() - p->runningSince >= 2.0);
                if ((start && runs) || (!start && state == "stopped"))
                {
                    letGo();
                    json more = {{"pressed", true}};
                    if (!p->stoppedBefore.empty())
                    {
                        more["wasStoppedByFaults"] = p->stoppedBefore;
                        more["note"] = "tell the owner why it had stopped: it may again";
                    }
                    return Reply::of(said(state, more));
                }
                if (this->now() - p->since >= limit)
                {
                    letGo();
                    const std::string secs = std::to_string(static_cast<int>(limit));
                    return Reply::failed(start ? "the engine did not start within " + secs + " s; Claude's press was let go"
                                               : "the engine did not stop within " + secs + " s; Claude's press was let go",
                                         said(state, told({{"pressed", true}})));
                }
                return std::nullopt;
            },
            cancel, limit + host_.limits.jobSeconds);
        // the job given up on (its wait ran out, the call cancelled, the inbox closing) never runs again: the press is let
        // go by a job of its own, which nobody waits for (the Driver lets go of it on its own clock besides)
        if (const std::uint64_t token = p->token.load(); token != 0 && !p->released.load())
        {
            host_.inbox.post([this, token]() -> std::optional<Reply> {
                if (host_.engine.release)
                    host_.engine.release(token);
                return Reply::of(nullptr);
            });
            // the press was made: the inbox's "nothing was done" would not be true. A job that threw (the inbox's own
            // words) is said as what it was, not as a time that ran out
            if (r.isError && r.value.value("error", std::string()).rfind("an error inside the app stopped this", 0) == 0)
                return error(r.value["error"].get<std::string>()
                             + "; Claude's press of the start key was made and has been let go. What the engine is doing "
                               "now: get_status");
            return error(std::string(stopped(cancel) ? "the call was cancelled" : "the call's time ran out")
                         + " after Claude's press of the start key was made; the press has been let go. What the engine is "
                           "doing now: get_status");
        }
        return r;
    }

    json peaksOf(const PredictCurve& curve)
    {
        std::vector<double> speeds;   // those peakPlace reads on a predicted curve
        for (const PredictPoint& p : curve.points)
            if (p.valid && !p.limited)
                speeds.push_back(p.speed);
        const auto peak = [&](PeakOf quantity, const char* unit, double scale) {
            const PeakPlace place = peakPlace(curve, quantity, kPeakShare, peakBridge(speeds));
            json places = json::array();
            for (const PeakSpan& s : place.spans)
            {
                const auto fifty = [](double w) { return std::round(w / kRpmToRad / 50.0) * 50.0; };
                if (std::any_of(speeds.begin(), speeds.end(), [&](double w) { return w > s.from && w < s.to; }))
                    places.push_back({{"from_rpm", fifty(s.from)}, {"to_rpm", fifty(s.to)}});
                else
                    places.push_back({{"rpm", std::round(s.speed / kRpmToRad)}});
            }
            return json{{unit, std::round(place.value / scale * 10.0) / 10.0},
                        {"rpm", std::round(place.speed / kRpmToRad)},
                        {"places", std::move(places)}};
        };
        return {{"peakTorque", peak(PeakOf::torque, "Nm", 1.0)}, {"peakPower", peak(PeakOf::power, "kW", 1000.0)}};
    }

    Result Tools::predict(const json&, const std::atomic<bool>* cancel)
    {
        auto copy = std::make_shared<Copy>();
        Result taken = job(
            [this, copy]() -> std::optional<Reply> {
                copy->sim = host_.sim ? host_.sim() : nullptr;
                if (!copy->sim)
                    return Reply::failed("the engine is not ready yet");
                copy->text = host_.document.build().save();
                return Reply::of(nullptr);
            },
            cancel);
        if (taken.isError)
            return taken;
        Build build(copy->sim->fields());
        std::vector<std::string> warnings;
        std::string err;
        if (!build.load(copy->text, BuildPart::Whole, warnings, err))
            return error("the build could not be copied for the prediction");
        PredictCurve curve;
        bool okRun = false, timedOut = false, cancelled = false, yielded = true;
        const auto deadline = std::chrono::steady_clock::now()
                              + std::chrono::duration_cast<std::chrono::steady_clock::duration>(
                                  std::chrono::duration<double>(host_.limits.predictSeconds));
        runStoppable(
            [&](const std::atomic<bool>* stop) {
                if (!(yielded = yieldToOthers(stop, cancel, deadline)))
                    return;
                running_ = true;
                PredictOptions o;
                o.onPoint = [&, stop] {
                    ++points_;
                    yieldToOthers(stop, cancel, deadline);
                };
                okRun = predictCurve(copy->sim, build, o, curve, err, stop);
                running_ = false;
            },
            cancel, host_.limits.predictSeconds, timedOut, cancelled);
        if (cancelled)
            return error("cancelled");
        if (!yielded)
            return error("the app is busy with its own curve or calibration; try again in a while");
        if (timedOut)
        {
            char words[200];
            std::snprintf(words, sizeof words,
                          "the machine took more than %g s for this curve (the app may be busy, or the machine slow): "
                          "try again, or run_dyno over a narrower range",
                          host_.limits.predictSeconds);
            return error(words);
        }
        if (!okRun)
            return error("this build cannot be put on the predictor");
        json points = json::array();
        for (const PredictPoint& p : curve.points)
        {
            if (!std::isfinite(p.torque) || !std::isfinite(p.power))
                continue;
            const double rpm = p.speed / kRpmToRad;
            points.push_back({{"rpm", std::round(rpm)}, {"torqueNm", std::round(p.torque * 10.0) / 10.0},
                              {"powerKW", std::round(p.power / 100.0) / 10.0}, {"settled", p.settled}});
        }
        json out = peaksOf(curve);
        out["points"] = std::move(points);
        out["note"] = "full throttle, a warm engine held at each speed; the build's copy, not the engine playing. A peak whose "
                      "`places` hold a range or more than one place has a flat top: give the range or both, not one speed";
        return ok(out);
    }

    Result Tools::dyno(const json& a, const std::atomic<bool>* cancel)
    {
        const double from = a["from_rpm"].get<double>(), to = a["to_rpm"].get<double>();
        if (!std::isfinite(from) || !std::isfinite(to) || from < 500.0 || to > 20000.0 || to - from < 200.0
            || to - from > 10000.0)
            return error("from_rpm and to_rpm: 500 to 20000, from below to by 200 to 10000");
        auto copy = std::make_shared<Copy>();
        Result taken = job(
            [this, copy]() -> std::optional<Reply> {
                copy->sim = host_.sim ? host_.sim() : nullptr;
                if (!copy->sim)
                    return Reply::failed("the engine is not ready yet");
                copy->text = host_.document.build().save();
                return Reply::of(nullptr);
            },
            cancel);
        if (taken.isError)
            return taken;
        Build build(copy->sim->fields());
        std::vector<std::string> warnings;
        std::string err;
        if (!build.load(copy->text, BuildPart::Whole, warnings, err))
            return error("the build could not be copied for the dyno");
        DynoPlan plan;
        plan.from = from * kRpmToRad;
        plan.to = to * kRpmToRad;
        plan.spacing = std::max(10.0, (plan.to - plan.from) / 16.0);
        DynoCurve curve;
        bool okRun = false, timedOut = false, cancelled = false;
        bool yielded = true;
        const auto deadline = std::chrono::steady_clock::now()
                              + std::chrono::duration_cast<std::chrono::steady_clock::duration>(
                                  std::chrono::duration<double>(host_.limits.dynoSeconds));
        runStoppable(
            [&](const std::atomic<bool>* stop) {
                if (!(yielded = yieldToOthers(stop, cancel, deadline)))
                    return;
                running_ = true;
                // the dyno reports its progress now and then: the place it waits while the app's own work runs
                okRun = runDyno(copy->sim, build, plan, curve, err,
                                [&, stop](double) {
                                    ++points_;
                                    yieldToOthers(stop, cancel, deadline);
                                },
                                stop);
                running_ = false;
            },
            cancel, host_.limits.dynoSeconds, timedOut, cancelled);
        if (cancelled)
            return error("cancelled");
        if (!yielded)
            return error("the app is busy with its own curve or calibration; try again in a while");
        if (timedOut)
            return error("the dyno run was stopped at " + std::to_string(static_cast<int>(host_.limits.dynoSeconds))
                         + " s: nothing was changed; ask for a narrower range of speeds");
        if (!okRun)
            return error("this build cannot be put on the dyno");
        json points = json::array();
        for (const DynoPoint& p : curve.points)
            if (std::isfinite(p.torque) && std::isfinite(p.power))
                points.push_back({{"rpm", std::round(p.speed / kRpmToRad)}, {"torqueNm", std::round(p.torque * 10.0) / 10.0},
                                  {"powerKW", std::round(p.power / 100.0) / 10.0}});
        json out = {{"points", std::move(points)}, {"note", "a full-throttle sweep of the build's copy"}};
        if (curve.faults > 0)
            out["faults"] = curve.faults;
        return ok(out);
    }

    bool Tools::yieldToOthers(const std::atomic<bool>* stop, const std::atomic<bool>* cancel,
                              std::chrono::steady_clock::time_point deadline)
    {
        if (!host_.othersBusy)
            return true;
        while (host_.othersBusy())
        {
            if (stopped(stop) || stopped(cancel) || std::chrono::steady_clock::now() >= deadline)
                return false;
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
        }
        return true;
    }

    // ---- who drives, and a turn's limits -----------------------------------------------------------------------------

    const char* driverName(Driver d) noexcept
    {
        return d == Driver::Chat ? "the chat" : "Claude Desktop";
    }

    bool Drivers::take(Driver who, std::string& why)
    {
        std::lock_guard<std::mutex> lock(mutex_);
        if (count_ > 0 && holder_ != who)
        {
            why = std::string(driverName(holder_)) + " is using the build now; try again when it is done";
            return false;
        }
        holder_ = who;
        ++count_;
        return true;
    }

    void Drivers::release(Driver who)
    {
        std::lock_guard<std::mutex> lock(mutex_);
        if (count_ > 0 && holder_ == who)
            --count_;
    }

    bool Drivers::held() const
    {
        std::lock_guard<std::mutex> lock(mutex_);
        return count_ > 0;
    }

    Turn::Turn(Tools& tools, Drivers& drivers, Driver who, std::function<double()> clock)
        : tools_(tools), drivers_(drivers), who_(who), clock_(std::move(clock))
    {
        if (!clock_)
            clock_ = [&t = tools_] { return t.now(); };
        active_ = drivers_.take(who_, why_);
        started_ = clock_();
    }

    Turn::~Turn()
    {
        if (active_)
            drivers_.release(who_);
    }

    Result Turn::call(const std::string& name, const json& arguments, const std::atomic<bool>* cancel)
    {
        const Limits& l = tools_.limits();
        if (!active_)
            return error(why_);
        if (calls_ >= l.turnCalls)
            return error("this turn has made its " + std::to_string(l.turnCalls) + " tool calls; answer with what you have");
        if (clock_() - started_ > l.turnSeconds)
            return error("this turn has run out of time; answer with what you have");
        if (bytes_ >= l.turnBytes)
            return error("this turn's tool results are at their limit; answer with what you have");
        ++calls_;
        Result r = tools_.call(name, arguments, cancel);
        std::size_t n = r.text().size();
        if (n > l.resultBytes)
        {
            r = error("the result was too large (" + std::to_string(n) + " bytes); ask for less, such as one section");
            n = r.text().size();
        }
        bytes_ += n;
        return r;
    }
}
