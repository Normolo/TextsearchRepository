#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace textsearch {

/// Unique, never-reused identifier assigned to an uploaded document.
using DocId = std::uint32_t;

/// A list of tokens/terms produced from one piece of text.
using Tokens = std::vector<std::string>;

/// Several token lists processed together (one per text), so that expensive
/// filters such as the external stemmer can work on a whole batch at once.
using TokenBatch = std::vector<Tokens>;

} // namespace textsearch
