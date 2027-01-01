// ui/views/engine/EngineChoice.h: the engine's layout as one choice (docs/handoffs/ie3-engine-layout.md): a shape, then how many
// cylinders, then its crank or its angle where that shape and count have more than one.
//
// Each choice is a shipped build's own crank (content/builds/engines), so none can be one the simulator refuses; a count that has
// none (a V5) is not offered. A choice writes a whole engine: its banks, pins and firing, the nearest listed layout for what
// the simulator takes from there (its headers, its idle), and each cylinder's size as it was.
#pragma once

#include "kit/bind/Fields.h"

#include <string>
#include <vector>

namespace tee::ui::engine
{
    enum class Shape { row, vee, flat, w, rotary };
    inline constexpr int kShapes = 5;
    const char* shapeName(Shape s);   // "Inline", "V", "Flat", "W", "Rotary"

    struct Choice
    {
        Shape shape = Shape::row;
        int count = 1;                  // cylinders, or a rotary's rotors
        const char* kind = "";          // "60 deg", "Crossplane": "" where this shape and count have one crank
        int listed = 0;                 // engine.layout: the nearest of the simulator's seventeen
        std::vector<double> bankAngle;  // degrees, a bank each
        std::vector<int> bank;          // and for each cylinder (a rotary: each rotor): its bank,
        std::vector<double> pin;        // its pin, degrees,
        std::vector<int> fireRev;       // the turn it fires in,
        std::vector<double> place;      // and its place along the crank
    };
    // In the order they are offered: a shape's together, its counts rising, a count's own first the one a count alone means.
    const std::vector<Choice>& choices();
    std::vector<int> countsOf(Shape s);
    std::vector<const Choice*> kindsOf(Shape s, int count);

    // What runs, as a choice. A crank the simulator refuses is not what runs: the listed engine is (`refused`).
    struct Chosen
    {
        const Choice* choice = nullptr;   // the choice it is, by its banks' angles and how they fire; none: set by hand
        Shape shape = Shape::row;         // how it stands, and how many, whether it is a choice or not
        int count = 0;
        bool known = false;     // false: a document that says no engine
        bool offered = false;   // the rows are for it: not a two-stroke, nor a document that has no engine of its own to set
        bool refused = false;
        bool likeDial = false;  // the build's listed layout stands and counts as it does: a crank set by hand is from that one
        bool listed = false;    // it is the simulator's own list that gives it, not the build
    };
    Chosen chosenOf(const FieldDoc& doc);

    // The choice made the build's own engine in one gesture. Each cylinder is kept: a new count is a new displacement. Nothing is
    // written, and true returned, where that choice runs already.
    bool choose(FieldDoc& doc, const Choice& to, std::string* why = nullptr);
    // The rows' buttons: "shape.<0..4>" (the count kept, or the nearest that shape has), "count.<n>", "kind.<0..>" of this count.
    bool chooseById(FieldDoc& doc, const std::string& id, std::string* why = nullptr);
}
