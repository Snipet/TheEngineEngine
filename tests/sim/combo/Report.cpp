// tests/sim/combo/Report.cpp: a verdict through Catch (Combo.h, report), and the line each run prints.
#include "Combo.h"

#include <catch2/catch_test_macros.hpp>
#include <algorithm>

#include <cmath>
#include <cstdlib>
#include <cstdio>
#include <filesystem>
#include <fstream>

namespace combo
{
    namespace
    {
        int knownOf(const Verdict& v, const std::string& c, const std::string& build, const std::string& scenario)
        {
            int n = 0;
            for (const Failure& f : v.failures)
                if (known(c, build, scenario, f.check, f.event) != nullptr || shiftCutRuled(c, f))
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
        return knownCount;
    }
} // namespace combo
