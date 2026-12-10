// ui/views/tune/TuneRows.cpp: see TuneRows.h. Each rule names its reader in sim/.
#include "views/tune/TuneRows.h"

#include <cmath>

namespace tee::ui::tune
{
    namespace
    {
        double get(const FieldDoc& doc, const char* path)
        {
            const int i = doc.find(path);
            return i < 0 ? std::nan("") : doc.get(i);
        }
        bool under(const std::string& path, const char* prefix)
        {
            const std::string p = std::string("ecu.") + prefix;
            return path == p || path.rfind(p + ".", 0) == 0 || path.rfind(p + "[", 0) == 0;
        }
        // Read only by the Maps ECU (Ecu::control1, sim/ecu/ecu.fm:299-306 under model1(); Ecu1::control, ecu1.fm:157-198;
        // overBoost: ecu.fm:351, control1's input)
        const char* const kMapsOnly[] = { "limiter", "launch", "overrun", "knock", "idle", "traction", "antiLag",
                                          "nitrous", "maps", "overBoost" };
        // Read only for a diesel (sim/combustion/heavy.fm: `on` needs fuelUse, :189; rated speed engine.fm:526)
        const char* const kDieselOnly[] = { "governor", "droop", "highIdle", "ratedSpeed", "fuelBoost", "afc",
                                            "engineBrake", "brakeSwitch", "brakeValve", "brakeMin", "exhaustBrake",
                                            "exBrakeSwitch", "exBrakeLimit", "exBrakeLeak", "fuelCurveRpm",
                                            "fuelCurveMg", "torqueMax", "powerMax" };
        bool notRead(const RowsState& s, const std::string& path)
        {
            if (!s.maps)
                for (const char* b : kMapsOnly)
                    if (under(path, b))
                        return true;
            if (!s.diesel)
                for (const char* b : kDieselOnly)
                    if (under(path, b))
                        return true;
            // Pops: the reference petrol charge only (combustion.fm:96-109: a diesel's and charge1's take none)
            if (under(path, "pops") && (s.maps || s.diesel || s.burn1))
                return true;
            // a diesel under Maps (D2's read and measure, docs/handoffs/d2-diesel-under-maps.md; the lead's ruling, 10 Dec
            // 22:46): its limiter is a fuel cut whatever its kind (ecu1.fm:180, LIMIT_FUEL unless gasoline; the soft band
            // and retard are the soft kind's, limiter.fm:100); the overrun's cut is not taken (ecu.fm:369-376); the diesel's
            // burn reads no spark, knock retard or lambda (combustion.fm chargeDiesel), so knock control and the spark and
            // lambda maps are not read
            if (s.maps && s.diesel
                && (under(path, "limiter.kind") || under(path, "limiter.soft") || under(path, "limiter.retard")
                    || under(path, "overrun") || under(path, "knock") || under(path, "maps.spark") || under(path, "maps.sparkAuto")
                    || under(path, "maps.lambda") || under(path, "maps.lambdaAuto")))
                return true;
            return false;
        }
    }

    bool ecuRowRead(const RowsState& s, const std::string& path) { return !s.known || !notRead(s, path); }

    bool mapTableRead(const FieldDoc& doc, int mapField, int autoField)
    {
        if (mapField < 0 || (autoField >= 0 && doc.get(autoField) >= 0.5))
            return false;
        const Map16 m = doc.map(mapField);
        return m.nx >= 1 && m.ny >= 1;
    }

    RowsState rowsState(const FieldDoc& doc)
    {
        RowsState s;
        const double model = get(doc, "ecu.model");
        s.known = std::isfinite(model);
        if (!s.known)
            return s;
        s.maps = std::lround(model) == 1;
        const double kind = get(doc, "fuel.kind"), fm = get(doc, "fuel.model");
        s.diesel = std::isfinite(kind) && std::lround(kind) == 1;
        s.burn1 = std::isfinite(fm) && std::lround(fm) == 1;
        return s;
    }

    std::vector<std::string> ecuRowsNotRead(const FieldDoc& doc)
    {
        const RowsState s = rowsState(doc);
        std::vector<std::string> out;
        if (!s.known)
            return out;
        for (int i = 0; i < doc.count(); ++i)
        {
            const FieldInfo& info = doc.info(i);
            if (!info.hidden && info.path.rfind("ecu.", 0) == 0 && notRead(s, info.path))
                out.push_back(info.path);
        }
        return out;
    }

    std::vector<std::string> ecuRowsNotes(const FieldDoc& doc)
    {
        const RowsState s = rowsState(doc);
        std::vector<std::string> out;
        if (!s.known)
            return out;
        if (!s.maps)
            out.push_back("THE REFERENCE ECU: LAUNCH, TRACTION, ANTI-LAG, NITROUS, KNOCK, IDLE AND THE MAPS ARE MAPS'.");
        if (!s.diesel)
            out.push_back("GOVERNOR AND BRAKES: A DIESEL'S.");
        if (s.maps && s.diesel)
            out.push_back("A DIESEL: NO SPARK, KNOCK, LAMBDA OR OVERRUN CUT TO SET; ITS LIMITER CUTS FUEL, ONLY ITS SPEED.");
        if (s.diesel)
            out.push_back("POPS: A PETROL ENGINE'S.");
        else if (s.maps && !s.diesel)
        {
            const double ex = get(doc, "exhaust.model");
            const bool builder = std::isfinite(ex) && std::lround(ex) == 1;
            out.push_back(builder ? "POPS: UNDER MAPS, OVERRUN FUEL MAKES THEM."
                                  : "POPS: UNDER MAPS, OVERRUN FUEL WITH THE BUILDER EXHAUST.");
        }
        else if (s.burn1 && !s.diesel)
            out.push_back("POPS: THE FUELS BURN MAKES ITS OWN.");
        return out;
    }
}
