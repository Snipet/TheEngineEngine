// ui/kit/bind/host/LoadWords.h: what the last load of a build found in its file (tee::Build::loadNotes), in the words a
// person reads, in their units: one place for the status line, GARAGE's list and the question before a save
// (docs/handoffs/fp-load-warnings.md). The assistant has the notes as data (assistant/src/Tools.cpp).
#pragma once

#include "kit/bind/Fields.h"
#include "kit/bind/Units.h"

#include "tee/Build.h"

#include <string>
#include <vector>

namespace tee::ui
{
    // One line of the list: "Idle trim: 1500 in the file, out of its range; cut to 800 rpm".
    std::string loadNoteLine(const LoadNote& note, const FieldDoc& doc, const Units& units);
    // The whole list of the build as it is: a value edited since the load is no more in it.
    std::vector<std::string> loadNoteLines(const tee::Build& build, const FieldDoc& doc, const Units& units);
    // The status line's sentence of the last load alone: "1 value was out of its range and was cut: Idle trim 1500 to
    // 800 rpm", or "3 values were cut: Idle trim 1500 to 800 rpm, and 2 more: see GARAGE". "" when that load changed no
    // value. In the forms it can take, the longest first: whoever has little room shows the first that fits whole (never a
    // part of one: the end says where the rest is), and the last, "3 values were cut: see GARAGE", fits anywhere.
    std::vector<std::string> loadSentences(const tee::Build& build, const FieldDoc& doc, const Units& units);
    std::string loadSentence(const tee::Build& build, const FieldDoc& doc, const Units& units);   // the first of them
    // What a save would lose (files::BuildFile::cutIn): "The file has Idle trim 1500; this build has 800." "" for none.
    std::string cutWords(const std::vector<LoadNote>& cut, const FieldDoc& doc, const Units& units);
}
