// tests/sim/combo/Report.cpp: a verdict through Catch (Combo.h, report), and the line each run prints.
#include "Combo.h"

#include <catch2/catch_test_macros.hpp>
#include <algorithm>

#include <cmath>
#include <cstdlib>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <set>

namespace combo
{
    namespace
    {
        bool isClickCheck(const Failure& f)
        {
            return f.check == "click" || f.check == "click-shift-cut";
        }

        // the row's figure at an event: the median over its copies, else the nominal draw's window
        double eventFigure(const Verdict& v, const std::string& event, double* bound)
        {
            *bound = -1.0;
            double nominal = -1.0;
            for (const auto& w : v.windows)   // the event's worst window, and its bound
                if (w.event == event && (nominal < 0.0 || w.excess > nominal))
                {
                    *bound = w.bound;
                    nominal = w.excess;
                }
            const auto it = v.medianExcess.find(event);
            return it != v.medianExcess.end() ? it->second : nominal;
        }

        // a filed record holds a click at its event while the row's median is at or under its ceiling (and always in
        // a tier without copies, which judges neither a rise nor a staleness); a watch holds nothing (filedWord)
        bool filedHolds(const Verdict& v, const std::string& c, const std::string& build, const std::string& scenario,
                        const Failure& f)
        {
            return isClickCheck(f) && filedWord(v, c, build, scenario, f.event, true) == FiledWord::Holds;
        }

        // a record's nightly line: the row's median, its copies over the bound, and copy 0 (unmoved by the nudge)
        std::string watchLine(const Verdict& v, const std::string& event, double bound)
        {
            int over = 0, n = 0;
            double first = -1.0;
            if (const auto it = v.copiesExcess.find(event); it != v.copiesExcess.end())
                for (std::size_t i = 0; i < it->second.size(); ++i)
                {
                    const double x = it->second[i];
                    if (i == 0)
                        first = x;
                    ++n;
                    over += bound > 0.0 && x > bound ? 1 : 0;
                }
            char b[160];
            std::snprintf(b, sizeof b, "over its bound %.3f in %d of %d copies, copy 0 at %.3f", bound, over, n, first);
            return b;
        }

        int knownOf(const Verdict& v, const std::string& c, const std::string& build, const std::string& scenario)
        {
            int n = 0;
            for (const Failure& f : v.failures)
                if (known(c, build, scenario, f.check, f.event) != nullptr || shiftCutRuled(c, f) || filedHolds(v, c, build, scenario, f))
                    ++n;
            return n;
        }
    } // namespace


    void costWarning(const Verdict& v, const std::string& name)
    {
        if (v.costR > 4.0 && v.costR <= 8.0)
        {
            // a GitHub annotation where the line reaches the job's log (a failing entry's output), and the entry's own
            // log (LastTest.log, kept with the long run's tests) every night
            std::printf("::warning::fuzz cost: %s at %.2f R, over 4 R (the bound is 8 R: Combo.cpp, judgeFuzz)\n",
                        name.c_str(), v.costR);
            std::fflush(stdout);
            WARN("fuzz cost: " << name << " at " << v.costR << " R, over 4 R (the bound is 8 R)");
        }
    }

    int report(const Verdict& v, const std::string& c, const std::string& build, const std::string& scenario)
    {
        // R costs three runs a process: measured only when a cost is judged (the fuzz, which asks for it) or asked
        // for (TEE_COMBO_COST=1); the fast tier's budget (01-rules.md section 3) has no room for it in every case
        const double r = std::getenv("TEE_COMBO_COST") != nullptr ? costOfR() : costOfRIfMeasured();
        // idle and revs read n/a for a scenario without that stretch (a soak, a fuzz, a swap): not a stall
        char idle[24], revs[24];
        if (v.idle > 0.0)
            std::snprintf(idle, sizeof idle, "%5.0f rpm", v.idle * 30.0 / 3.14159265);
        else
            std::snprintf(idle, sizeof idle, "%9s", "n/a");
        if (v.revMax > 0.0)
            std::snprintf(revs, sizeof revs, "%5.0f rpm", v.revMax * 30.0 / 3.14159265);
        else
            std::snprintf(revs, sizeof revs, "%9s", "n/a");
        // the row's worst excess over its firing periods (its event windows', else the whole run's) against its bound,
        // pass or fail, at the line's end (no column before it moves): how near its bound a passing row sits, read from
        // one night's log (the lead's ruling, 27 Nov 19:03). "n/a" where no period or no bound is given
        // (X-068: each window has its own bound, so the row's figure is the window nearest its bound, its excess and
        // that bound; the same column. Where any window was judged by time or by the whole run, for want of a
        // reference event of its name, the line says so after it)
        double excess = -1.0, bound = -1.0, ratio = -1.0;
        int byTime = 0, byAny = 0, byWhole = 0;
        for (const auto& w : v.windows)
        {
            if (w.basis == "time")
                ++byTime;
            else if (w.basis == "any event")
                ++byAny;
            else if (w.basis == "whole run" && w.excess >= 0.0)
                ++byWhole;
            if (w.excess >= 0.0 && w.bound > 0.0 && w.excess / w.bound > ratio)
            {
                ratio = w.excess / w.bound;
                excess = w.excess;
                bound = w.bound;
            }
        }
        if (ratio < 0.0 && v.excessBound > 0.0)   // no window with a bound: the run's worst against the whole-run bound
        {
            excess = v.stepExcess;
            for (const auto& w : v.windows)
                excess = std::max(excess, w.excess);
            bound = v.excessBound;
        }
        char margin[128];
        if (excess >= 0.0 && bound > 0.0)
            std::snprintf(margin, sizeof margin, "excess %.2f of %.2f%s%s%s", excess, bound,
                          byTime > 0 ? " | fallback by time" : "", byAny > 0 ? " | fallback to any event" : "",
                          byWhole > 0 ? " | fallback to the whole run" : "");
        else
            std::snprintf(margin, sizeof margin, "excess n/a");
        // the records of Known.h that apply to this row and hold none of its failures (the lead's ruling, 28 Nov 21:26:
        // per record, where the row was played; a note, never a failure): on one sim tree the nominal draw reads the same
        // every night, so a record silent tonight stays silent until the tree changes, and a silent record nominates a
        // cure as a red row nominates a finding
        std::string silent;
        {
            const auto records = knownRecords(c, build, scenario);
            int quiet = 0;
            for (const Known* k : records)
            {
                bool held = false;
                for (const Failure& f : v.failures)
                    held = held || knownHolds(*k, f);
                if (!held)
                {
                    ++quiet;
                    silent += std::string(silent.empty() ? " | known silent: " : ", ") + k->id + " " +
                              (k->event != nullptr ? k->event : "(any event)") + " " + k->check;
                }
            }
            countKnown(static_cast<int>(records.size()), quiet);
        }
        std::printf("combo | %-40s | %-13s | %-12s | step %5.1f | dc %.4f | idle %s | revs %s | %.2f R | %4.1f %% core | "
                    "%s | %s%s\n",
                    c.c_str(), build.c_str(), scenario.c_str(), v.stepMax, v.dcMax, idle, revs,
                    r > 0 ? v.coreShare / r : 0.0, 100.0 * v.coreShare,
                    v.failures.empty() ? "ok" : (v.failures.size() == static_cast<std::size_t>(knownOf(v, c, build, scenario))
                                                     ? "ok (known findings only)"
                                                     : "FAILED"),
                    margin, silent.c_str());
        // a spec changed while running makes the engine configure() again, and that redraws the cylinders' biases from
        // wherever the stream stands (engine.fm:2217, :684): after the change each copy (another moment) is another
        // engine, as the application's is for a person who changes it at another moment (the lead's ruling, 30 Dec 19:06).
        // So a flip's or a step's interval after the change is engine to engine, wider than a moment's; when the biases
        // become a function of the build alone (HEAT's form A), these rows narrow and are run again
        if (v.copiesTaken > 1 && (scenario == "flip" || scenario == "step"))
            std::printf("redraw | %s | %s | %s | its windows after the change are read across the redraw of the biases "
                        "(engine to engine), over %d copies\n", c.c_str(), build.c_str(), scenario.c_str(), v.copiesTaken);
        // the count of windows at each event against the reference's (read on the nominal copy): kept for the count check's
        // factor, which is drawn from a night of them (the lead's ruling, 23:59)
        if (!v.windowCount.empty())
        {
            std::error_code ec;
            std::filesystem::create_directories("out/combo", ec);
            std::ofstream csv("out/combo/counts.csv", std::ios::app);
            for (const auto& [e, nn] : v.windowCount)
                if (csv)
                    csv << c << "," << build << "," << scenario << "," << e << "," << nn.first << "," << nn.second << "\n";
        }
        // over copies: each event's figure in each copy and its bound, for the gate's own error (X, 23 Dec)
        if (v.copiesTaken > 1)
            for (const auto& [e, xs] : v.copiesExcess)
            {
                double b = -1.0;
                (void)eventFigure(v, e, &b);
                std::printf("copies | %s | %s | %s | %s | bound %.4f |", c.c_str(), build.c_str(), scenario.c_str(), e.c_str(), b);
                for (double x : xs)
                    std::printf(" %.4f", x);
                std::printf("\n");
                // and under out/ beside runs.csv (never committed): every copy's figure, the row's event and its bound
                std::error_code ec;
                std::filesystem::create_directories("out/combo", ec);
                std::ofstream csv("out/combo/copies.csv", std::ios::app);
                if (csv)
                {
                    csv << c << "," << build << "," << scenario << "," << e << "," << b;
                    for (double x : xs)
                        csv << "," << x;
                    csv << "\n";
                }
            }
        std::fflush(stdout);
        // a row a run for the measurements' table (docs/measurements/combo/), under out/ (never committed)
        {
            std::error_code ec;
            std::filesystem::create_directories("out/combo", ec);
            std::ofstream csv("out/combo/runs.csv", std::ios::app);
            if (csv)
                csv << c << "," << build << "," << scenario << "," << v.stepMax << "," << v.dcMax << ","
                    << v.idle * 30.0 / 3.14159265 << "," << v.revMax * 30.0 / 3.14159265 << ","
                    << (r > 0 ? v.coreShare / r : 0.0) << "," << v.coreShare << "," << v.failures.size() << ","
                    << excess << "," << bound << "\n";   // the row's excess and its bound, at the end (-1: none)
        }
        // the reference must be of the row's own script (the lead's ruling, 29 Nov 00:01): a label no table entry names,
        // or a reference of another script, fails the row, so a new scenario cannot borrow one silently
        if (!referenceFits(scenario, v.referenceScript))
            FAIL_CHECK(c << " / " << build << " / " << scenario << ": judged against a reference of another script ("
                         << (v.referenceScript.empty() ? "none" : v.referenceScript) << "), or a scenario no table entry "
                         << "names (combo::scenarioScript: "
                         << (scenarioScript(scenario) != nullptr ? scenarioScript(scenario) : "none named") << ")");
        int knownCount = 0;
        for (const Failure& f : v.failures)
        {
            if (const Filed* fr = isClickCheck(f) ? filedFor(c, build, scenario, f.event) : nullptr)
            {
                double b = -1.0;
                const double m = eventFigure(v, f.event, &b);
                const FiledWord fw = filedWord(v, c, build, scenario, f.event, true);
                if (fw == FiledWord::Watch)
                {
                    // a watch holds nothing: the row is red by its own copies, and the record says so beside it
                    std::printf("filed %s (a watch: its ceiling %.3f under the bound %.3f): %s / %s / %s: %s: red by the row's own "
                                "copies, median %.3f; %s\n", fr->id, fr->ceiling, b, c.c_str(), build.c_str(), scenario.c_str(),
                                f.event.c_str(), m, watchLine(v, f.event, b).c_str());
                    FAIL_CHECK(c << " / " << build << " / " << scenario << ": " << f.check << ": " << f.detail
                                 << " (filed " << fr->id << " is a watch: it holds nothing)");
                    continue;
                }
                if (fw == FiledWord::Holds)
                {
                    ++knownCount;
                    WARN("filed " << fr->id << " (" << fr->kind << "; " << fr->date << ", " << fr->owner << "): " << c << " / "
                                  << build << " / " << scenario << ": " << f.check << ": " << f.event << ": median " << m
                                  << " over " << v.copiesTaken << " copies, within its ceiling " << fr->ceiling
                                  << " (filed at " << fr->median << " over " << fr->copies << ")");
                }
                else
                    FAIL_CHECK("filed " << fr->id << " ROSE: " << c << " / " << build << " / " << scenario << ": "
                                        << f.event << ": median " << m << " over " << v.copiesTaken
                                        << " copies, over its ceiling " << fr->ceiling << " (filed at " << fr->median
                                        << " over " << fr->copies << "): " << f.detail);
                continue;
            }
            if (shiftCutRuled(c, f))
            {
                ++knownCount;
                WARN("ruled (the lead, 23:15): " << c << " / " << build << " / " << scenario << ": " << f.detail);
            }
            else if (const Known* k = known(c, build, scenario, f.check, f.event))
            {
                ++knownCount;
                WARN("known " << k->id << " (" << k->date << ", " << k->owner << "): " << c << " / " << build << " / "
                              << scenario << ": " << f.check << ": " << f.detail);
            }
            else
                FAIL_CHECK(c << " / " << build << " / " << scenario << ": " << f.check << ": " << f.detail);
        }
        // the count check (the lead's ruling, 24 Dec): read on the nominal copy, in a [nightly] case (its reference's
        // count over copies); a count over kCountFactor x its reference's and kCountMore more is red unless a "count" record
        // holds it; a record whose row no longer counts over the factor is red as stale; a count from kCountWarn x, or one at
        // or under a quarter of a reference's of 4 or more, is a warning
        if (nightlyCase())
            for (const auto& [event, nn] : v.windowCount)
            {
                const int n = nn.first, nRef = nn.second;
                const bool over = n >= kCountFactor * nRef && n - nRef >= kCountMore;
                const bool falls = nRef >= 4 && 4 * n <= nRef;
                const Filed* cr = filedFor(c, build, scenario, event, "count");
                char line[400];
                std::snprintf(line, sizeof line, "%s / %s / %s / %s: %d windows against its reference's %d", c.c_str(),
                              build.c_str(), scenario.c_str(), event.c_str(), n, nRef);
                if ((over || falls) && cr != nullptr)
                    std::printf("COUNT | %s | held by %s (%s; %s)\n", line, cr->id, cr->kind, cr->owner);
                else if (over)
                    FAIL_CHECK("count: " << line << ": over " << kCountFactor << " x and " << kCountMore
                                         << " more, and no record holds it (Filed.h, check \"count\")");
                else if (cr != nullptr)
                    FAIL_CHECK("filed " << cr->id << " STALE (count): " << line << ": no longer over " << kCountFactor
                                        << " x nor under a quarter: take the record out (" << cr->owner << ")");
                else if (n >= kCountWarn * nRef && n - nRef >= kCountMore)
                    std::printf("::warning::count near its factor: %s\n", line);
                else if (falls)
                    std::printf("::warning::count falls: %s\n", line);
            }
        // the gap test's warnings (a row that may have two humps: the lead's ruling, 13:36: a warning seen twice is the cue
        // to make the row's 40 copies and file or dismiss a "bimodal" record)
        for (const std::string& w : v.bimodalWarn)
            std::printf("::warning::bimodal: %s / %s / %s / %s\n", c.c_str(), build.c_str(), scenario.c_str(), w.c_str());
        // a "bimodal" record's events: judged by the share of 15 copies over the bound
        for (const auto& [event, ko] : v.shareOver)
        {
            const Filed* br = filedFor(c, build, scenario, event, "bimodal");
            char line[320];
            std::snprintf(line, sizeof line, "%s / %s / %s / %s: %d of %d copies over its bound", c.c_str(), build.c_str(),
                          scenario.c_str(), event.c_str(), ko.first, ko.second);
            if (br == nullptr)
                FAIL_CHECK("bimodal without its record: " << line);
            else if (ko.first >= kBimodalRed)
                std::printf("BIMODAL | %s | held by %s (%s; %s)\n", line, br->id, br->kind, br->owner);
            else if (ko.first <= kBimodalStale)
                FAIL_CHECK("filed " << br->id << " STALE (bimodal): " << line << ": take the record out (" << br->owner << ")");
            else
                std::printf("BIMODAL | %s | under %d: said (%s)\n", line, kBimodalRed, br->id);
        }
        // NEAR (the third stage undecided at 40 copies): printed every night with its ratio; one with no filed record fails
        // the census (the lead's ruling, 22:57: looked at once, then filed as kind "near" with its floor and ceiling)
        for (const auto& [event, off] : v.offLine)
        {
            std::vector<double> s = off;
            std::sort(s.begin(), s.end());
            std::string figs;
            char b[16];
            for (double x : off)
            {
                std::snprintf(b, sizeof b, " %.2f", x);
                figs += b;
            }
            std::printf("second line | %s | %s | %s | %s | %zu engines off the line:%s of its bound, median %.2f (said, never "
                        "red)\n", c.c_str(), build.c_str(), scenario.c_str(), event.c_str(), off.size(), figs.c_str(),
                        s.empty() ? -1.0 : s[s.size() / 2]);
        }
        for (const Verdict::Near& nr : v.nearRows)
        {
            const Filed* fr = filedFor(c, build, scenario, nr.event);
            std::printf("NEAR | %s | %s | %s | %s | median %.3f of its bound over %d copies, its interval %.3f to %.3f | %s%s%s\n",
                        c.c_str(), build.c_str(), scenario.c_str(), nr.event.c_str(), nr.median, nr.copies, nr.low, nr.high,
                        fr != nullptr ? fr->id : "no record", nr.note.empty() ? "" : " | ", nr.note.c_str());
            if (fr == nullptr)
            {
                // a warning, not a failure (the lead's ruling, 23 Dec 23:07): a row draws into the band by chance; the
                // steward's nightly read lists these, and a row on three of its reads gets its record
                char line[512];
                std::snprintf(line, sizeof line,
                              "NEAR with no record: %s / %s / %s / %s: median %.3f of its bound over %d copies, its interval "
                              "%.3f to %.3f%s%s", c.c_str(), build.c_str(), scenario.c_str(), nr.event.c_str(), nr.median,
                              nr.copies, nr.low, nr.high, nr.note.empty() ? "" : ": ", nr.note.c_str());
                // (the long run's step lifts every ::warning:: line from the log into the job's summary: K, 24 Dec)
                std::printf("::warning::%s\n", line);
            }
        }
        // the list mode's figures (x-known-ceiling): make-held.py reads these lines; every one, whatever its figure. The
        // %a figures are its; the decimals beside them a reader's
        for (const Verdict::Listed& l : v.listRows)
            std::printf("LIST | %s | %s | %s | %s | first 40: %a %a %a; median of %d %a; of its steady bound %a (40) %a (%d), "
                        "the bound %a (%d copies), width %.4f | first 40 %.3f / %.3f / %.3f, median of %d %.3f, %.4f (40) and "
                        "%.4f (%d) of its bound | basis %s\n",
                        c.c_str(), build.c_str(), scenario.c_str(), l.event.c_str(), l.low40, l.median40, l.high40, l.copies,
                        l.medianAll, l.ratio40, l.ratioAll, l.copies, l.bound, l.referenceCopies, l.width, l.low40,
                        l.median40, l.high40, l.copies, l.medianAll, l.ratio40, l.ratioAll, l.copies, l.basis.c_str());
        // the held rows (x-known-ceiling): each read tonight against its listed interval; red ones are failures above
        for (const Verdict::HeldRead& h : v.heldRows)
        {
            std::printf("HELD | %s | %s | %s | %s | %s: its 14th, median and 27th of %d %.3f / %.3f / %.3f, the listed 27th "
                        "%.3f; its median %.3f of its bound | %s\n",
                        c.c_str(), build.c_str(), scenario.c_str(), h.event.c_str(), h.id.c_str(), h.copies, h.low, h.median,
                        h.high, h.listedHigh, h.ofBound, h.word.c_str());
            if (h.word.rfind("back under", 0) == 0)
                std::printf("::warning::held %s back under %.2f of its bound: %s / %s / %s / %s: its median %.3f of it over %d "
                            "copies: it leaves the list when the list is made again\n",
                            h.id.c_str(), kHeldBackUnder, c.c_str(), build.c_str(), scenario.c_str(), h.event.c_str(),
                            h.ofBound, h.copies);
        }
        // a filed record whose event the row no longer fails by a click (NEAR or not): its lines (filedSaid)
        for (const FiledLine& fl : filedLines(v, c, build, scenario))
        {
            if (fl.word == FiledWord::Rose)
                FAIL_CHECK(fl.line);   // (a watch's own red: its median grown over its red ceiling, confirmed)
            else
                std::printf("%s\n", fl.line.c_str());
        }
        return knownCount;
    }

    std::vector<std::string> filedSaid(const Verdict& v, const std::string& c, const std::string& build,
                                       const std::string& scenario)
    {
        std::vector<std::string> out;
        for (const FiledLine& fl : filedLines(v, c, build, scenario))
            out.push_back(fl.line);
        return out;
    }

    std::vector<FiledLine> filedLines(const Verdict& v, const std::string& c, const std::string& build,
                                      const std::string& scenario)
    {
        std::vector<FiledLine> out;
        std::set<std::string> seenEvents;
        for (const auto& w : v.windows)
        {
            if (!seenEvents.insert(w.event).second)
                continue;
            const Filed* fr = filedFor(c, build, scenario, w.event);
            if (fr == nullptr || v.copiesTaken <= 1)
                continue;
            bool failed = false;
            for (const Failure& f : v.failures)
                failed = failed || (isClickCheck(f) && f.event == w.event);
            if (failed)
                continue;
            bool nearRow = false;
            for (const Verdict::Near& nr : v.nearRows)
                nearRow = nearRow || nr.event == w.event;
            double b = -1.0;
            const double m = eventFigure(v, w.event, &b);
            char line[640];
            // (stale is SAID, not red: the lead's ruling, 31 Dec 14:44: a record whose click went away, as X-097's would
            // if g-pipe-mean lands, comes out by the floor's own rule in the next file, and the night is not red for it)
            const FiledWord fw = filedWord(v, c, build, scenario, w.event, false);
            const auto pooled = v.watchPooled.find(w.event);
            if (fw == FiledWord::Rose)
                std::snprintf(line, sizeof line, "filed %s ROSE (a watch's red ceiling): %s / %s / %s: %s: median %.3f over %d copies "
                              "and %.3f over the 80 pooled with %d fresh draws, both over its red ceiling %.3f (filed at %.3f; %s); %s",
                              fr->id, c.c_str(), build.c_str(), scenario.c_str(), w.event.c_str(), m, v.copiesTaken,
                              pooled->second, kConfirmCopies, fr->ceiling, fr->median, fr->owner, watchLine(v, w.event, b).c_str());
            else if (fw == FiledWord::Stale)
                std::snprintf(line, sizeof line, "filed %s STALE: %s / %s / %s: %s: median %.2f over %d copies, under its floor %.2f "
                              "and its all-off bound %.2f: said, not red: take the record out (filed at %.3f, %s)",
                              fr->id, c.c_str(), build.c_str(), scenario.c_str(), w.event.c_str(), m, v.copiesTaken, fr->floor, b,
                              fr->median, fr->owner);
            else
                std::snprintf(line, sizeof line, "filed %s: %s / %s / %s: %s:%s median %.2f over %d copies, its bound %.2f, over its "
                              "floor %.2f%s; %s: held, said", fr->id, c.c_str(), build.c_str(), scenario.c_str(), w.event.c_str(),
                              nearRow ? " NEAR," : "", m, v.copiesTaken, b, fr->floor,
                              pooled != v.watchPooled.end() ? " (over its red ceiling at 40, not by the 80 pooled)" : "",
                              watchLine(v, w.event, b).c_str());
            out.push_back({fw, line});
        }
        return out;
    }

    FiledWord filedWord(const Verdict& v, const std::string& c, const std::string& build, const std::string& scenario,
                        const std::string& event, bool rowFails)
    {
        const Filed* r = filedFor(c, build, scenario, event);
        if (r == nullptr)
            return FiledWord::None;
        if (v.copiesTaken <= 1)
            return rowFails ? FiledWord::Holds : FiledWord::None;
        double b = -1.0;
        const double m = eventFigure(v, event, &b);
        const bool watch = std::string(r->check) == "watch";
        if (rowFails)
        {
            if (watch)
                return FiledWord::Watch;   // (holds nothing: the row is red by its own judging)
            return m <= r->ceiling ? FiledWord::Holds : FiledWord::Rose;
        }
        if (watch && m > r->ceiling)
        {
            // its red ceiling, confirmed by the 80 pooled with fresh draws (judgeCopies' watchPooled): red only so
            const auto it = v.watchPooled.find(event);
            if (it != v.watchPooled.end() && it->second > r->ceiling)
                return FiledWord::Rose;
        }
        return m >= 0.0 && m < r->floor && (b <= 0.0 || m < b) ? FiledWord::Stale : FiledWord::Said;
    }
} // namespace combo
