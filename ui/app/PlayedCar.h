// ui/app/PlayedCar.h: the car the simulator plays for a build, as the interface draws it (FP; the lead's ruling, 24 Dec: THE
// CHART DRAWS WHAT THE SIMULATOR PLAYS). A build's fields do not say it: with "Gear it for the engine" on, the default, the
// simulator chooses the ratios and the final drive; the eighteen-speed has ratios of its own; the reference's car (car.model
// 0) has its own tyres, drag and rolling too. So nothing here is worked out from the fields: FrameServices::playedCar asks the
// simulator (ServiceCar, app/host/PlayedCar.h) and CAR draws the answer.
#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace tee::ui
{
    struct PlayedCar
    {
        enum class Drive
        {
            unknown,   // no answer yet: no program, or it stopped
            gears,
            belt,      // a CVT: overall holds its lowest and its highest ratio, and it plays any between
        };
        Drive drive = Drive::unknown;
        // Turns of the crank to one of the driven wheels, the first gear first: the gearbox, the final drive, a motorcycle's
        // primary and chain, all in it.
        std::vector<double> overall;
        double held = 0.0;         // rad/s: a belt's, the crank speed it holds with the pedal down, by its ratio
        double radius = 0.0;       // m: the driven tyres'
        double drag = 0.0;         // N per (m/s)^2: half the air's density times the drag area
        double roll = 0.0;         // N: the rolling resistance at a walk
        double rollGrowth = 0.0;   // its growth with the speed: roll (1 + rollGrowth v^2)
        bool current = false;      // of the build as it is, not as it was a moment ago
        std::uint64_t answer = 0;  // which answer this is, counted from 1: moves when another car is drawn
        double efficiency = 1.0;   // the crank's power that reaches the wheels

        // The reference's tyres (car.model 0) are no compound's: the most they push over the car's weight, and how fast they come to
        // it, share u / sqrt(1 + u^2) at u = slip speed / (0.12 + 0.025 v) (car.fm, step). 0: the compound's curve.
        double grip = 0.0;
        // Their push over the load, at a slip (a share of the speed) and a speed (m/s): that law.
        double push(double kappa, double v) const
        {
            const double u = kappa * v / (0.12 + 0.025 * v);
            return grip * u / std::sqrt(1.0 + u * u);
        }
        // Of the reference's car too, for the vehicle model to be made like it (views/car/CarRows.h, vehicleFrom):
        double finalDrive = 0.0;     // its part of `overall`
        double reverse = 0.0;        // turns of the crank to one of the wheels', in reverse
        double wheelInertia = 0.0;   // kg m^2, each of its four
        double clutch = 0.0;         // N m: the most its clutch passes, fully in
        double braking = 0.0;        // the most its brakes hold, over the car's weight
        double air = 0.0;            // kg/m^3: the air a vehicle model's car would meet

        bool known() const noexcept { return drive != Drive::unknown && !overall.empty(); }
        // Road speed (m/s) at a crank speed (rad/s) in gear g, from 0.
        double speedAt(double crank, int g) const { return crank / overall[static_cast<std::size_t>(g)] * radius; }
        // The crank speed (rad/s) a belt gives at v (m/s), pedal down: the one it holds, or what its nearer end makes of v.
        double beltCrank(double v) const
        {
            const double wheel = v / radius;
            return std::clamp(held, wheel * overall.back(), wheel * overall.front());
        }
        // The power (W) the road takes at v (m/s), on the level.
        double needs(double v) const { return (drag * v * v + roll * (1.0 + rollGrowth * v * v)) * v; }
    };
}
