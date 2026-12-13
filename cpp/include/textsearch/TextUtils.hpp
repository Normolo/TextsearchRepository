#pragma once

#include "textsearch/Types.hpp"

#include <string>
#include <string_view>
#include <vector>

/// Low-level string helpers shared by the analyzer and the service.
namespace textsearch::text {

[[nodiscard]] std::string trim(std::string_view s);
[[nodiscard]] std::string toLower(std::string s);

/// True for ASCII punctuation characters.
[[nodiscard]] bool isPunctuation(char c) noexcept;

/// Removes leading and trailing punctuation, e.g. "(isn't," -> "isn't".
[[nodiscard]] std::string trimPunctuation(std::string_view s);

/// Replaces common UTF-8 typographic punctuation (curly quotes, dashes,
/// ellipsis) with ASCII equivalents so the ASCII-based filters handle them.
[[nodiscard]] std::string normaliseTypography(std::string_view s);

/// Whitespace tokenization: splits on any run of whitespace.
[[nodiscard]] Tokens tokenize(std::string_view s);

/// Splits text into sentences. A sentence ends at '.', '!' or '?' followed
/// by whitespace (closing quotes/brackets may sit in between) or at a blank
/// line. Internal whitespace is collapsed to single spaces.
[[nodiscard]] std::vector<std::string> splitSentences(std::string_view s);

} // namespace textsearch::text
