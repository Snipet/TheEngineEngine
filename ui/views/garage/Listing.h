// ui/views/garage/Listing.h: what GARAGE shows of its library, as both of its screens compute it (the hand-laid
// GarageWorkspace and the funkgui::ui pilot GarageView, card UI-P1): which builds a search, a part filter and a sort
// leave, in order; a card's line about a build; the words of a load's message; the hover help of the bar's controls.
// One copy of each, so the two screens cannot drift apart while they stand side by side.
#pragma once

#include "views/garage/Describe.h"
#include "views/garage/Library.h"

#include <cstdint>
#include <string>
#include <vector>

namespace tee::ui::garage
{
    enum class Sort : std::uint8_t { name, power, displacement, layout };
    enum class Filter : std::uint8_t { all, whole, engine, car, tune };

    // The bar's words and hover help, in the enums' order.
    extern const char* const kSortWords[4];      // "NAME" "POWER" "DISPLACEMENT" "LAYOUT"
    extern const char* const kSortHelp[4];
    extern const char* const kFilterWords[5];    // "ALL" "BUILDS" "ENGINES" "CARS" "TUNES"
    extern const char* const kFilterHelp[5];

    std::string lower(std::string s);
    // A bar button's width for its words (10-px spaced capitals, about 8 px a letter): 24 + 8 a character.
    float wordsWidth(const std::string& s) noexcept;

    // The builds a search (case-blind, in the name, the sentence and the notes), a part filter and a sort leave:
    // indexes into `all`, in order. Sorted by name A to Z, else by peak power or displacement (the most first) or by
    // the layout's cylinders (the fewest first), what has no number last, ties by name.
    // `hay`, when given, is haystacks(all, doc) made since `all` or the document last changed (a caller that filters
    // at every key keeps it, as the pilot GarageView does); else each build's words are made here.
    std::vector<int> listing(const std::vector<BuildSummary>& all, const FieldDoc& doc, const std::string& query,
                             Filter filter, Sort sort, const std::vector<std::string>* hay = nullptr);
    // What a search looks in, a build each: its name, its sentence and its notes, in lower case.
    std::vector<std::string> haystacks(const std::vector<BuildSummary>& all, const FieldDoc& doc);

    // A card's line: the engine in a sentence, else the first two quantities a car or a tune sets ("mass 1480 kg,
    // ..."); "" when neither.
    std::string cardLine(const BuildSummary& b, const FieldDoc& doc, const Units& units);

    // What a load says when it worked ("Put the engine in" ...), by the part loaded.
    const char* loadWords(Part part) noexcept;
    // The chosen card's load button: its words and its help, by the chosen build's part.
    const char* loadButtonWords(Part part) noexcept;
    const char* loadButtonHelp(Part part) noexcept;
    // A card's tag: "CURRENT", "CURRENT  * UNSAVED", "YOURS" or "SHIPPED".
    std::string cardTag(const BuildSummary& b, bool unsaved);
}
