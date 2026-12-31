// ui/views/car/CarRows.h: CAR's rows the simulator does not read in the build's present state (the lead's rule of 26 Nov, no
// row a person could touch to no effect; ruled for CAR on 24 Dec: docs/handoffs/fp-car-rows.md). By the vehicle's model, its kind, its gearbox,
// the number of its gears, whether it is geared for its engine, and its driven wheels; each row to its reader in sim/vehicle (car.fm, takeSpec). CAR's
// pages leave them out (sectionOmits, its own pages' absent lines), and the search answers with the reason. build.car.rows and its
// nightly proof hold each on the simulator, bit for bit.
#pragma once

#include "app/PlayedCar.h"
#include "app/Workspace.h"
#include "kit/bind/Fields.h"
#include "kit/bind/Units.h"

#include <string>
#include <vector>

namespace tee::ui::car
{
    enum class Kind
    {
        unknown,     // no car.model in the document (a rig's demo): nothing is left out
        reference,   // car.model 0: the reference's car, truck or bike: its own gears, tyres, drag and brakes
        car,         // the vehicle model's car or truck
        bike,        // and its motorcycle
    };
    Kind kindOf(const FieldDoc& doc);
    // Why the simulator does not read `path` now, in a sentence a person can act on; "" where it reads it.
    // `offered`: the page has the press (whyNoPress), and the reference's rows name it; else the model's row.
    std::string whyUnread(const FieldDoc& doc, const std::string& path, bool offered = true);
    // Each path of `section` ("car", "env") it does not read now, in the document's order.
    std::vector<std::string> unread(const FieldDoc& doc, const std::string& section);
    // What makes the vehicle model's car the one the reference plays (`reference`: PlayedCar of car.model 0): each field and its
    // value, car.model first (the lead's ruling, 24 Dec: the same car, with its controls). Its driven wheels (all four: the
    // reference's tyres push with the whole weight), tyres, drag, brakes and gears. A field that is not at its default is
    // the build's own and is left out, and with one of the gearbox's own, all of the gearbox's. Empty: `reference` is not known, or
    // whyNoPress has a reason.
    struct Write
    {
        int field = -1;
        double value = 0.0;
        bool held = false;   // at the field's limit, short of what the car plays
    };
    std::vector<Write> vehicleFrom(const FieldDoc& doc, const PlayedCar& reference);
    // Why the press is not offered for this build, in a sentence: it would give another vehicle. "": it is.
    std::string whyNoPress(const FieldDoc& doc, const PlayedCar& reference);
    // The one way the pressed truck differs from the reference's (MEASURED on every shipped build as a truck, docs/handoffs/fp-car-rows.md:
    // the median 0.94 times to 100 km/h, four from 0.85 to 0.89): the vehicle model's paddle shift takes 0.21 s, the reference's truck's 0.53.
    inline constexpr const char* kTruckDiffers = "A truck shifts quicker with it: some 6 % sooner to 100 km/h, at most 15 %.";
    bool isTruck(const FieldDoc& doc);
    // And the other: an engine whose torque the reference's clutch does not hold (it is sized for a four-stroke of that size, car.fm:
    // a rotary makes about twice that): it slips for most of a pull, where the vehicle model's slips from each shift until it is
    // brought up to the torque. No word of speed: shifted at the redline both may slip all the way (docs/handoffs/fp-car-rows.md).
    // Asked of the build's own figures, not of its kind of engine: the predicted torque over the upper half of its speeds, on the
    // average a tenth or more over what the clutch passes. MEASURED on all 220 files: five so, whose clutch slips for 0.83 to 1.00 of a
    // pull; pressed, and a gear held, it takes hold 1.0 to 1.7 s after the shift.
    inline constexpr const char* kClutchDiffers = "The reference's clutch slips on this engine; the vehicle model's takes hold in 1 to 2 s.";
    // A clutch the build states itself (car.clutchTorque) is kept by the press: where it is the one that slips, that is said in its place.
    inline constexpr const char* kOwnClutch = "This build's own clutch slips on this engine, and the vehicle model keeps it.";
    // The predicted torque that a clutch has to hold: its average over the upper half of the engine's speeds; 0: no curve.
    double pullTorque(const DynoTrace& predicted);
    inline bool slipsUnder(double pull, double clutch) { return clutch > 0.0 && pull > 1.1 * clutch; }
    inline bool clutchSlips(const PlayedCar& reference, const DynoTrace& predicted) { return slipsUnder(pullTorque(predicted), reference.clutch); }
    // What those writes would change, for the button's hover: each field by its label, the value it gets and, in brackets, the one it
    // has; the ratios together. In at most `most` characters: whole, or its last fields counted.
    std::string changesSaid(const FieldDoc& doc, const std::vector<Write>& writes, const Units& units, std::size_t most);
    // Moves when any of those answers would.
    std::uint64_t rowsKey(const FieldDoc& doc);
}
