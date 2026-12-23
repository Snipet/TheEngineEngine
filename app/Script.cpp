// app/Script.cpp: Script.h.
#include "Script.h"
#include "input/Keys.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <set>
#include <sstream>

namespace tee::app
{
    namespace
    {
        bool number(const std::string& text, double& out)
        {
            if (text.empty())
                return false;
            char* end = nullptr;
            out = std::strtod(text.c_str(), &end);
            return end != nullptr && *end == '\0' && out == out;
        }

        bool comparison(const std::string& op)
        {
            return op == ">" || op == "<" || op == ">=" || op == "<=" || op == "==" || op == "!=";
        }

        // A row's words, up to its comment: apart at blanks, or from a quote to the next one ("my build.json": one word,
        // its blanks and any # in it kept). False for a quote left open, or with more of a word after it.
        bool wordsOf(const std::string& row, std::vector<std::string>& out)
        {
            const char* const blanks = " \t\r\v\f";
            for (std::size_t i = row.find_first_not_of(blanks); i != std::string::npos && row[i] != '#';
                 i = row.find_first_not_of(blanks, i))
            {
                std::size_t end = 0;
                if (row[i] == '"')
                {
                    end = row.find('"', i + 1);
                    if (end == std::string::npos)
                        return false;
                    out.push_back(row.substr(i + 1, end - i - 1));
                    ++end;
                    if (end < row.size() && row[end] != '#' && std::string(blanks).find(row[end]) == std::string::npos)
                        return false;
                }
                else
                {
                    end = std::min(row.find_first_of(std::string(blanks) + "#", i), row.size());
                    out.push_back(row.substr(i, end - i));
                }
                i = end;
                if (i >= row.size())
                    break;
            }
            return true;
        }
    }

    bool parseScript(const std::string& text, Script& out, std::string& why)
    {
        out = {};
        std::istringstream in(text);
        std::string row;
        int lineNo = 0;
        double last = 0.0;
        bool ended = false;
        const auto fail = [&](const std::string& what) {
            why = "line " + std::to_string(lineNo) + ": " + what;
            return false;
        };
        while (std::getline(in, row))
        {
            ++lineNo;
            std::vector<std::string> w;
            if (!wordsOf(row, w))
                return fail("a quote that is not closed, or closed inside a word");
            if (w.empty())
                continue;
            if (ended)
                return fail("a line after the script's end: it would never be run");
            ScriptEvent e;
            e.line = lineNo;
            if (!number(w[0], e.time) || e.time < 0.0)
                return fail("'" + w[0] + "' is no time in seconds");
            if (w.size() < 2)
                return fail("a time and nothing to do at it");
            const std::string& verb = w[1];
            const auto arg = [&](std::size_t i, double& v) { return i < w.size() && number(w[i], v); };

            if (verb == "key" && w.size() == 4 && (w[3] == "down" || w[3] == "up"))
            {
                if (input::keyFromName(w[2]) == 0)
                    return fail("no key '" + w[2] + "' (shell/input/Keys.h names them)");
                e.kind = ScriptEvent::Kind::key;
                e.name = w[2];
                e.a = w[3] == "down" ? 1.0 : 0.0;
            }
            else if (verb == "tap" && (w.size() == 3 || w.size() == 4))
            {
                double hold = 0.1;
                if (w.size() == 4 && (!number(w[3], hold) || hold <= 0.0))
                    return fail("tap's time is seconds above 0");
                if (input::keyFromName(w[2]) == 0)
                    return fail("no key '" + w[2] + "' (shell/input/Keys.h names them)");
                e.kind = ScriptEvent::Kind::key;
                e.name = w[2];
                e.a = 1.0;
                out.events.push_back(e);
                e.time += hold;
                e.a = 0.0;
            }
            else if (verb == "set" && w.size() == 4 && arg(3, e.a))
            {
                e.kind = ScriptEvent::Kind::set;
                e.name = w[2];
            }
            else if (verb == "pointer" && w.size() == 5 && arg(3, e.a) && arg(4, e.b)
                     && (w[2] == "move" || w[2] == "down" || w[2] == "up" || w[2] == "click"))
            {
                e.kind = ScriptEvent::Kind::pointer;
                e.name = w[2];
            }
            else if (verb == "wheel" && w.size() == 5 && arg(2, e.a) && arg(3, e.b) && arg(4, e.c))
                e.kind = ScriptEvent::Kind::wheel;
            else if (verb == "shot" && w.size() == 3)
            {
                e.kind = ScriptEvent::Kind::shot;
                e.name = w[2];
            }
            else if (verb == "expect" && w.size() == 5 && comparison(w[3]) && arg(4, e.a))
            {
                e.kind = ScriptEvent::Kind::expect;
                e.name = w[2];
                e.op = w[3];
            }
            else if (verb == "expect" && w.size() == 6 && w[2] == "param" && comparison(w[4]) && arg(5, e.a))
            {
                e.kind = ScriptEvent::Kind::expect;
                e.name = "param " + w[3];
                e.op = w[4];
            }
            else if (verb == "expect" && w.size() == 6 && w[2] == "sent" && comparison(w[4]) && arg(5, e.a))
            {
                e.kind = ScriptEvent::Kind::expect;
                e.name = "sent " + w[3];
                e.op = w[4];
            }
            else if (verb == "await" && (w.size() == 7 || (w.size() == 8 && (w[2] == "param" || w[2] == "sent")))
                     && comparison(w[w.size() - 4]) && arg(w.size() - 3, e.a) && w[w.size() - 2] == "within"
                     && arg(w.size() - 1, e.b) && e.b > 0.0)
            {
                e.kind = ScriptEvent::Kind::await;
                e.name = w.size() == 8 ? w[2] + " " + w[3] : w[2];
                e.op = w[w.size() - 4];
            }
            else if (verb == "open" && w.size() == 3)
            {
                e.kind = ScriptEvent::Kind::open;
                e.name = w[2];
            }
            else if (verb == "quality" && w.size() == 3 && (w[2] == "full" || w[2] == "economy"))
            {
                e.kind = ScriptEvent::Kind::quality;
                e.a = w[2] == "economy" ? 1.0 : 0.0;
            }
            else if (verb == "windowclose" && w.size() == 2)
                e.kind = ScriptEvent::Kind::windowClose;
            else if (verb == "windowkey" && w.size() == 3)
            {
                double n = 0.0;
                if ((w[2][0] != 'f' && w[2][0] != 'F') || !number(w[2].substr(1), n) || n < 1.0 || n > 12.0
                    || n != static_cast<int>(n))
                    return fail("windowkey takes f1 to f12, not '" + w[2] + "'");
                e.kind = ScriptEvent::Kind::windowKey;
                e.name = w[2];
                e.a = n;
            }
            else if (verb == "drop" && w.size() >= 3 && w[2] != "window" && (w[2] != "app" || w.size() >= 4))
            {
                // (`drop window FILE` is refused, not read as a drop of two files: the window needs no word)
                e.kind = ScriptEvent::Kind::drop;
                e.a = w[2] == "app" ? 1.0 : 0.0;
                e.files.assign(w.begin() + (w[2] == "app" ? 3 : 2), w.end());
            }
            else if (verb == "print" && w.size() == 2)
                e.kind = ScriptEvent::Kind::print;
            else if (verb == "end" && w.size() == 2)
            {
                e.kind = ScriptEvent::Kind::end;
                out.end = e.time;
                ended = true;
            }
            else
                return fail("'" + row + "' is no event (app/Script.h lists them)");
            last = std::max(last, e.time);
            out.events.push_back(e);
        }
        std::stable_sort(out.events.begin(), out.events.end(),
                         [](const ScriptEvent& x, const ScriptEvent& y) { return x.time < y.time; });
        if (!ended && !out.events.empty())
            out.end = last;
        return true;
    }

    bool loadScript(const std::string& path, Script& out, std::string& why)
    {
        std::ifstream in(path, std::ios::binary);
        if (!in)
        {
            why = "cannot read " + path;
            return false;
        }
        std::ostringstream text;
        text << in.rdbuf();
        if (!parseScript(text.str(), out, why))
        {
            why = path + ": " + why;
            return false;
        }
        return true;
    }

    const char* verbOf(const ScriptEvent& e)
    {
        switch (e.kind)
        {
            case ScriptEvent::Kind::key: return "key";
            case ScriptEvent::Kind::set: return "set";
            case ScriptEvent::Kind::pointer: return "pointer";
            case ScriptEvent::Kind::wheel: return "wheel";
            case ScriptEvent::Kind::shot: return "shot";
            case ScriptEvent::Kind::expect: return "expect";
            case ScriptEvent::Kind::print: return "print";
            case ScriptEvent::Kind::quality: return "quality";
            case ScriptEvent::Kind::open: return "open";
            case ScriptEvent::Kind::end: return "end";
            case ScriptEvent::Kind::windowKey: return "windowkey";
            case ScriptEvent::Kind::drop: return "drop";
            case ScriptEvent::Kind::windowClose: return "windowclose";
            case ScriptEvent::Kind::await: return "await";
        }
        return "?";
    }

    int failScriptLine(const ScriptEvent& e, const std::string& why)
    {
        std::fprintf(stderr, "FAILED: script line %d: %s\n", e.line, why.c_str());
        return 1;
    }

    ScriptCount countScript(const Script& script, std::size_t read)
    {
        ScriptCount c;
        std::set<int> lines, unrun;
        for (std::size_t i = 0; i < script.events.size(); ++i)
        {
            const ScriptEvent& e = script.events[i];
            if (e.kind == ScriptEvent::Kind::end)
                continue;
            lines.insert(e.line);
            if (i >= read)
                unrun.insert(e.line);
            if (e.kind == ScriptEvent::Kind::expect || e.kind == ScriptEvent::Kind::await)
                ++c.checks;
        }
        c.lines = static_cast<int>(lines.size());
        c.linesRun = c.lines - static_cast<int>(unrun.size());
        c.unrun.assign(unrun.begin(), unrun.end());
        return c;
    }

    int sayScriptDone(const Script& script, std::size_t read, int checksMade)
    {
        const ScriptCount c = countScript(script, read);
        for (const int line : c.unrun)
            std::fprintf(stderr, "FAILED: script line %d was never run: the run ended first\n", line);
        int failures = static_cast<int>(c.unrun.size());
        if (c.unrun.empty() && checksMade != c.checks)
        {
            std::fprintf(stderr, "FAILED: the script has %d checks, and %d were made\n", c.checks, checksMade);
            ++failures;
        }
        std::printf("script: %d of %d lines run, %d of %d checks\n", c.linesRun, c.lines, checksMade, c.checks);
        return failures;
    }

    Script defaultScript(double seconds)
    {
        // The start key for a third of a second; the throttle held from 40 % to 65 % of the time; the start key held
        // from 80 % for long enough to switch off.
        Script s;
        std::string why;
        const auto at = [seconds](double share) { return std::to_string(seconds * share); };
        const std::string text = "0.2 key return down\n0.5 key return up\n" + at(0.40) + " key w down\n" + at(0.65)
                                 + " key w up\n" + at(0.80) + " key return down\n"
                                 + std::to_string(seconds * 0.80 + 1.3) + " key return up\n";
        parseScript(text, s, why);
        s.end = seconds;
        return s;
    }

    ScriptClock::Read ScriptClock::read(double run, bool known, double x)
    {
        if (awaiting == nullptr)
            return Read::held;
        const bool held = known && compareScript(x, awaiting->op, awaiting->a);
        if (!held && run - since <= awaiting->b)
            return Read::waiting;
        stood += run - since;
        awaiting = nullptr;
        return held ? Read::held : Read::missed;
    }

    bool compareScript(double x, const std::string& op, double y)
    {
        if (op == ">")
            return x > y;
        if (op == "<")
            return x < y;
        if (op == ">=")
            return x >= y;
        if (op == "<=")
            return x <= y;
        if (op == "==")
            return x == y;
        return x != y;
    }
}
