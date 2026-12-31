#include "views/car/CarRows.h"

#include "kit/bind/Binding.h"
#include "kit/inspect/ValueEdit.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iterator>
#include <string_view>

namespace tee::ui::car
{
    namespace
    {
        // sim/vehicle/vspec.fm: car.gearbox
        enum Box { kDualClutch = 2, kAutomatic = 3, kBelt = 4, kEighteen = 5 };
        // car.kind, car.drive
        constexpr int kTruck = 1, kMotorcycle = 2, kFront = 0, kAll = 2;

        int whole(const FieldDoc& doc, const char* path)
        {
            const int f = doc.find(path);
            return f < 0 ? 0 : static_cast<int>(std::lround(doc.get(f)));
        }
        template <std::size_t N>
        bool among(const std::string_view (&list)[N], std::string_view name)
        {
            return std::find(std::begin(list), std::end(list), name) != std::end(list);
        }

        // What the engine reads of spec.car with the reference's car: its kind, model and mass (Car::drive16's arguments), and a
        // truck's air system, whatever the model (engine.fm).
        constexpr std::string_view kReference[] = { "model", "kind", "mass", "truckAir" };
        // BikeSpec's: read by the motorcycle alone (bike.fm).
        constexpr std::string_view kBikeOnly[] = { "riderMass", "riderHeight", "riderForward", "tuck", "cdATuck", "pitchInertia", "bikeTyre",
                                                   "primaryRatio", "frontSprocket", "rearSprocket", "chainEfficiency", "chainLash", "slipper",
                                                   "slipperTorque", "quickshifter", "quickshiftCut", "autoBlip", "wheelieControl", "wheelieAngle",
                                                   "clutchDry" };
        // VehSpec's that a motorcycle's copy of it is not given (Car::takeSpec).
        constexpr std::string_view kCarOnly[] = { "drive", "track", "clA", "aeroBalance", "tyre", "gearbox", "reverseRatio", "finalDrive",
                                                  "shiftTime", "converterK", "converterRatio", "couplingPoint", "lockUp", "cvtLow", "cvtHigh",
                                                  "cvtEfficiency", "centreSplit", "centrePreload", "centreKSpeed", "centreKTorque", "centreLocked",
                                                  "frontPreload", "frontKSpeed", "frontKTorque", "frontLocked", "rearPreload", "rearKSpeed",
                                                  "rearKTorque", "rearLocked", "liveAxle" };
        // The road's: read by the vehicle model alone.
        constexpr std::string_view kRoad[] = { "surface", "surfaceLeft", "grade" };

        constexpr const char* kPress = "Not read by the reference's car. USE THE VEHICLE MODEL, at the head of CAR's page, gives the same car with it.";
        constexpr const char* kSetModel = "Not read by the reference's car. Set Vehicle model to Vehicle.";   // (no press)
    }

    Kind kindOf(const FieldDoc& doc)
    {
        if (doc.find("car.model") < 0)
            return Kind::unknown;
        if (whole(doc, "car.model") != 1)
            return Kind::reference;
        return whole(doc, "car.kind") == kMotorcycle ? Kind::bike : Kind::car;
    }

    std::string whyUnread(const FieldDoc& doc, const std::string& path, bool offered)
    {
        const Kind kind = kindOf(doc);
        if (kind == Kind::unknown)
            return {};
        const char* const why = !offered || whole(doc, "car.kind") == kMotorcycle ? kSetModel : kPress;
        const std::size_t dot = path.find('.');
        const std::string_view section = std::string_view(path).substr(0, dot);
        const std::string_view name = std::string_view(path).substr(dot + 1, path.find('[') == std::string::npos ? std::string::npos : path.find('[') - dot - 1);
        if (section == "env")
            return kind == Kind::reference && among(kRoad, name) ? why : "";
        if (section != "car")
            return {};
        if (kind == Kind::reference)
            return among(kReference, name) ? "" : why;
        const bool geared = whole(doc, "car.autoGearing") != 0;
        const std::size_t bracket = path.find('[');
        const bool past = name == "ratio" && bracket != std::string::npos && std::atoi(path.c_str() + bracket + 1) >= whole(doc, "car.gears");
        constexpr const char* kPast = "Past the last gear. Set more Forward gears to have it.";
        constexpr const char* kGeared = "Chosen for the engine. Switch off Gear it for the engine to set it.";
        if (kind == Kind::bike)
        {
            if (among(kCarOnly, name))
                return "A car's: a motorcycle does not read it.";
            return geared && name == "ratio" ? kGeared : past ? kPast : "";
        }
        if (among(kBikeOnly, name))
            return "A motorcycle's. Set Vehicle to Motorcycle.";
        const int box = whole(doc, "car.gearbox");
        if (box == kEighteen && (name == "gears" || name == "ratio" || name == "reverseRatio"))
            return "The eighteen-speed has ratios of its own.";
        if (box == kBelt && (name == "gears" || name == "ratio" || name == "gearEfficiency"))
            return "A CVT has no gears: its belt's ratios are its lowest and highest.";
        if (box != kBelt && (name == "cvtLow" || name == "cvtHigh" || name == "cvtEfficiency"))
            return "Read with the CVT.";
        if (box != kBelt && box != kAutomatic && (name == "converterK" || name == "converterRatio" || name == "couplingPoint" || name == "lockUp"))
            return "Read with a torque converter: the Automatic or the CVT.";
        // (gearbox.fm: a manual's paddles, the sequential's dogs and the eighteen-speed keep times of their own)
        if (name == "shiftTime" && box != kDualClutch && box != kAutomatic && box != kBelt)
            return "Read with the Dual clutch, the Automatic or the CVT: this gearbox shifts in its own time.";
        if (geared && (name == "ratio" || name == "reverseRatio" || name == "finalDrive"))
            return kGeared;
        if (past)
            return kPast;
        // The differentials of what is driven: a rear-driven car has the rear one alone, all three want all wheels.
        const int drive = whole(doc, "car.drive");
        if (drive != kAll && name.starts_with("centre"))
            return "No centre differential: set Driven wheels to All to have one.";
        if (drive != kAll && drive != kFront && name.starts_with("front") && name != "frontWeight")
            return "The front axle is not driven: set Driven wheels to Front or All.";
        if (drive == kFront && (name == "liveAxle" || (name.starts_with("rear") && name != "rearSprocket")))
            return "The rear axle is not driven: set Driven wheels to Rear or All.";
        return {};
    }

    std::vector<std::string> unread(const FieldDoc& doc, const std::string& section)
    {
        std::vector<std::string> out;
        for (int f = 0; f < doc.count(); ++f)
            if (const std::string& path = doc.info(f).path; path.rfind(section + ".", 0) == 0 && !whyUnread(doc, path).empty())
                out.push_back(path);
        return out;
    }

    namespace
    {
        // What is a person's own is what is not the Spec's default (a file names every field: a default typed in is not told from one
        // never touched, and undo brings either back).
        bool own(const FieldDoc& doc, int f) { return std::fabs(doc.get(f) - doc.info(f).def) > 1e-6 * std::max(1.0, std::fabs(doc.info(f).def)); }
        std::string ratioPath(std::size_t g) { return "car.ratio[" + std::to_string(g) + "]"; }
        // The gearbox is written whole, or not at all: the ratios of one with the final drive of another are no car's.
        bool ownGearbox(const FieldDoc& doc)
        {
            std::vector<std::string> gearbox{ "car.gearbox", "car.gears", "car.autoGearing", "car.finalDrive", "car.reverseRatio" };
            for (std::size_t g = 0; g < 18; ++g)
                gearbox.push_back(ratioPath(g));
            return std::any_of(gearbox.begin(), gearbox.end(), [&](const std::string& path) { const int f = doc.find(path); return f >= 0 && own(doc, f); });
        }
    }

    std::string whyNoPress(const FieldDoc& doc, const PlayedCar& reference)
    {
        // MEASURED (docs/handoffs/fp-car-rows.md): a motorcycle's one driven wheel takes up to 2.9 times as long to 100 km/h.
        if (whole(doc, "car.kind") == kMotorcycle)
            return "The vehicle model's motorcycle is another machine: it has one driven wheel, where this one pushes with its whole weight. To ride it, set Vehicle model to Vehicle.";
        // (the eighteen-speed has its ratios whatever Forward gears says; a CVT has none)
        const int box = whole(doc, "car.gearbox"), gears = box == kEighteen ? 18 : box == kBelt ? 0 : whole(doc, "car.gears");
        if (reference.known() && ownGearbox(doc) && static_cast<int>(reference.overall.size()) != gears)
            return "The vehicle model would drive with this build's own gearbox, " + (gears == 0 ? std::string("a CVT") : "of " + std::to_string(gears)) + ", where this car plays " +
                   std::to_string(reference.overall.size()) + " gears: another vehicle. To drive it, set Vehicle model to Vehicle.";
        return {};
    }

    double pullTorque(const DynoTrace& predicted)
    {
        double sum = 0.0;
        int n = 0;
        for (std::size_t i = 0; i < std::min(predicted.speed.size(), predicted.torque.size()); ++i)
            if (!predicted.limitedAt(i) && predicted.speed[i] > 0.5 * predicted.speed.back())
                sum += predicted.torque[i], ++n;
        return n > 0 ? sum / n : 0.0;
    }
    bool isTruck(const FieldDoc& doc) { return whole(doc, "car.kind") == kTruck; }

    std::vector<Write> vehicleFrom(const FieldDoc& doc, const PlayedCar& reference)
    {
        std::vector<Write> out;
        const int model = doc.find("car.model");
        if (!whyNoPress(doc, reference).empty() || model < 0 || !reference.known() || !reference.current || !(reference.grip > 0.0) || !(reference.air > 0.0))
            return out;
        out.push_back({ model, 1.0, false });
        const auto put = [&](const std::string& path, double v) {
            if (const int f = doc.find(path); f >= 0 && !own(doc, f))
            {
                const double kept = std::clamp(v, doc.info(f).min, doc.info(f).max);
                out.push_back({ f, kept, std::fabs(kept - v) > 1e-3 * std::fabs(v) });
            }
        };
        // sim/vehicle/vspec.fm's and tyre.fm's choices
        constexpr double kAllWheels = 2.0, kLike = 3.0, kTruckTyre = 8.0;
        const bool truck = whole(doc, "car.kind") == kTruck;
        put("car.drive", kAllWheels);
        // (and as one: on open differentials the wheel with the least on it spins alone, where the reference's tyres share the weight)
        for (const char* const lock : { "car.centreLocked", "car.frontLocked", "car.rearLocked" })
            put(lock, 1.0);
        put("car.tyre", truck ? kTruckTyre : kLike);
        put("car.tyreRadius", reference.radius);
        put("car.wheelInertia", reference.wheelInertia);
        put("car.cdA", 2.0 * reference.drag / reference.air);
        put("car.brakeDecel", reference.braking);
        put("car.gearEfficiency", 1.0);
        if (ownGearbox(doc))
            return out;
        const int fd = doc.find("car.finalDrive");
        const double last = fd < 0 ? 1.0 : std::clamp(reference.finalDrive, doc.info(fd).min, doc.info(fd).max);
        put("car.autoGearing", 0.0);
        put("car.gears", static_cast<double>(reference.overall.size()));
        put("car.finalDrive", last);
        put("car.reverseRatio", reference.reverse / last);
        for (std::size_t g = 0; g < reference.overall.size(); ++g)
            put(ratioPath(g), reference.overall[g] / last);
        return out;
    }

    std::string changesSaid(const FieldDoc& doc, const std::vector<Write>& writes, const Units& units, std::size_t most)
    {
        // A number in few digits, its unit once: "Drag area 7139 (7000) cm2".
        const auto digits = [&](const FieldInfo& info, double v) {
            const std::string text = valueNumber(info, v, units);
            char* end = nullptr;
            const double n = std::strtod(text.c_str(), &end);
            if (end == text.c_str())
                return text;
            char out[32];
            std::snprintf(out, sizeof out, std::fabs(n) >= 1000.0 ? "%.0f" : "%.4g", n);
            return std::string(out);
        };
        std::vector<std::string> said;
        int ratios = 0, locks = 0;
        std::string first, last, was;
        int heldRatios = 0;
        for (const auto& [f, v, held] : writes)
        {
            const FieldInfo& info = doc.info(f);
            const bool number = info.kind == FieldKind::number || info.kind == FieldKind::integer;
            const std::string to = number ? digits(info, v) : fieldText(info, v, units), from = number ? digits(info, doc.get(f)) : fieldText(info, doc.get(f), units);
            const bool ratio = info.path.rfind("car.ratio[", 0) == 0;   // (counted all: one may be what it was)
            if (info.path == "car.model" || (to == from && !ratio))
                continue;
            if (info.path.ends_with("Locked"))
            {
                if (locks++ == 0)
                    said.push_back({});   // (its place; its count below)
                continue;
            }
            if (!ratio)
            {
                const std::string unit = number ? valueUnit(info, units) : std::string();
                said.push_back(info.label.substr(0, info.label.find(" (")) + " " + to + " (" + from + ")" + (unit.empty() || unit == "gears" ? "" : " " + unit) + (held ? ", its limit" : ""));
                continue;
            }
            heldRatios += held ? 1 : 0;
            if (ratios++ == 0)
                first = to, was = from;
            last = to;
        }
        for (std::string& s : said)
            if (s.empty())
                s = std::to_string(locks) + " differentials locked (open)";
        if (ratios > 0)
            said.push_back(std::to_string(ratios) + " ratios " + first + " to " + last + " (" + was + ")" + (heldRatios > 0 ? ", " + std::to_string(heldRatios) + " at their limit" : ""));
        // As many whole as fit, the rest counted.
        for (std::size_t n = said.size(); n > 0; --n)
        {
            std::string all = said.front();
            for (std::size_t i = 1; i < n; ++i)
                all += "; " + said[i];
            if (n < said.size())
                all += "; and " + std::to_string(said.size() - n) + " more";
            if (all.size() <= most)
                return all + ".";
        }
        return {};
    }

    std::uint64_t rowsKey(const FieldDoc& doc)
    {
        return 1 + static_cast<std::uint64_t>(kindOf(doc)) + 8 * static_cast<std::uint64_t>(whole(doc, "car.gearbox")) +
               64 * static_cast<std::uint64_t>(whole(doc, "car.autoGearing") != 0) + 128 * static_cast<std::uint64_t>(whole(doc, "car.drive")) +
               512 * static_cast<std::uint64_t>(whole(doc, "car.gears")) + (static_cast<std::uint64_t>(whole(doc, "car.kind")) << 14);
    }
}
