#pragma once

#include <array>
#include <string_view>

namespace driver {

/// A sample document uploaded by the use cases.
struct FixtureDocument {
    std::string_view title;
    std::string_view text;
};

/// Five short documents, written so that the expected results can be worked
/// out by hand (default preprocessing: lowercase, stop words, punctuation):
///
///   term      postings (docId:tf)              df
///   caesar    1:5  2:1  3:2  4:1  5:1           5  (in every document: idf = 0)
///   rome      1:1  2:4  4:1                     3
///   senate    1:1  4:1  5:1                     3
///   warned    3:1  4:1  5:1                     3
///   brutus    3:3                               1
///
/// Document ids are assigned in this order, starting at 1.
inline constexpr std::array<FixtureDocument, 5> kFixtures{{
    {"Julius Caesar",
     "Julius Caesar crossed the Rubicon and marched on Rome. The Senate feared Caesar, and "
     "Caesar knew it! Was Caesar a tyrant or a reformer?\n"
     "\n"
     "Historians still argue about Caesar.\n"},
    {"Rome",
     "Rome grew from a small town into the capital of an empire. Roads led to Rome, and trade "
     "made Rome rich. Caesar was born in Rome.\n"},
    {"Brutus",
     "Brutus was a friend of Caesar. Brutus joined the conspirators who warned that Caesar "
     "would rule as king. In the end, Brutus struck.\n"},
    {"The Senate",
     "The Senate of Rome met in the Curia. Senators debated laws and warned Caesar about his "
     "growing power. He ignored every warning.\n"},
    {"Calpurnia's Dream",
     "Calpurnia dreamed that Caesar was in danger. She warned him not to go to the Senate on "
     "the Ides of March. He went anyway, ruling as he always had.\n"},
}};

} // namespace driver
