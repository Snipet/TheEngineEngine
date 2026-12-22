// ui/views/engine/SectionValves.cpp: see SectionValves.h.
#include "views/engine/SectionValves.h"

#include "views/valves/HeadBelow.h"
#include "views/valves/ValvesModel.h"

#include <cmath>

namespace tee::ui::engine
{
    SectionValves sectionValves(const FieldDoc& doc, double bore, const Units& units)
    {
        using Ink = SectionValves::Word::Ink;
        SectionValves s;
        const valves::HeadSizes h = valves::headOf(doc);
        s.dIn = h.known() ? h.in.d : 0.40 * bore;
        s.dEx = h.known() ? h.ex.d : 0.34 * bore;
        s.xIn = 0.24 * bore;
        s.xEx = 0.25 * bore;
        const double half = 0.5 * bore;
        if (const valves::HeadPlan ring = valves::planOf(h); ring.n > 0)
        {
            // the head from below, seen from the side: the first intake's place and the first exhaust's
            s.xIn = -ring.valve[0].x;
            s.xEx = ring.valve[static_cast<std::size_t>(h.in.n)].x;
            s.overlap = ring.touching;
        }
        // (clear of one another in the head's plane is not always clear in one cut: then spread in it)
        if (s.xIn + s.xEx < 0.5 * (s.dIn + s.dEx))
        {
            const double gap = std::max(0.0, (bore - s.dIn - s.dEx) / 3.0);
            s.xIn = half - gap - 0.5 * s.dIn;
            s.xEx = half - gap - 0.5 * s.dEx;
        }
        if (!h.known())
        {
            const double model = valves::fieldValue(doc, valves::VF::model);
            if (std::isfinite(model) && model < 0.5 && std::isfinite(valves::fieldValue(doc, valves::VF::valves)))
                s.words.push_back({ Ink::own, "NO VALVE SIZES UNDER THE CAM DIAL" });
            return s;
        }
        s.plug = 0.5 * ((s.xEx - 0.5 * s.dEx) - (s.xIn - 0.5 * s.dIn));
        const bool in = h.in.derived(), ex = h.ex.derived();
        s.words = { { Ink::label, "VALVES " }, { in ? Ink::own : Ink::stated, units.number(Quantity::length, h.in.d) }, { Ink::label, " / " },
                    { ex ? Ink::own : Ink::stated, units.number(Quantity::length, h.ex.d) }, { Ink::label, std::string(" ") + units.unit(Quantity::length).name } };
        if (h.held(h.in) || h.held(h.ex))   // (then they overlap too: this is why)
            s.words.push_back({ Ink::doubt, ", HELD AT THE BORE" });
        else if (s.overlap)
            s.words.push_back({ Ink::doubt, ", OVERLAPPING" });
        else if (in || ex)
            s.words.push_back({ Ink::own, in && ex ? ", DERIVED" : ", DIM: DERIVED" });
        return s;
    }
}
