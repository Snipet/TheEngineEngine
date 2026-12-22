// ui/views/engine/SectionValves.h: the two valves of the cylinder in section (package IE-3): how wide each is, where the cut
// meets it, and the line that says so. The sizes are valves::headOf's: the build's own, held at the bore as the simulator
// holds them, or the simulator's own where the build says 0. Free functions with no state.
//
// PLACES ARE THE DRAWING'S. The simulator knows no valve's place. They are those of the head from below (valves::planOf: the
// first intake's and the first exhaust's), so the two drawings agree. Two that would cross in this one cut though they fit side
// by side are spread, with one gap between them and to each wall; two wider than the bore together stand each against its wall,
// at their full size, one over the other. The line says in amber when the head's valves overlap, by the head from below's own
// rule, or that one was stated wider than the bore and is held at it.
//
// NO SIZES. Under the cam dial (valve.model 0) the engine uses none, and a document may say nothing of its valves (a view's
// stand-in): the drawing then takes the usual 0.40 and 0.34 of the bore, 0.24 and 0.25 from its axis, and under the cam dial
// the line says there is none.
#pragma once

#include "kit/bind/Fields.h"
#include "kit/bind/Units.h"

#include <string>
#include <vector>

namespace tee::ui::engine
{
    struct SectionValves
    {
        double dIn = 0.0, dEx = 0.0;   // m, as drawn
        double xIn = 0.0, xEx = 0.0;   // m, from the bore's axis: the intake's to the left, the exhaust's to the right
        double plug = 0.0;             // m, from the bore's axis to the right: the middle of the gap between the two
        bool overlap = false;
        struct Word
        {
            enum class Ink { label, stated, own, doubt };
            Ink ink = Ink::label;
            std::string text;
        };
        std::vector<Word> words;       // the line, a run an ink; empty: nothing to say
    };
    SectionValves sectionValves(const FieldDoc& doc, double bore, const Units& units);
}
