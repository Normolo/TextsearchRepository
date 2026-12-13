#include "textsearch/TextUtils.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <utility>

namespace textsearch::text {

namespace {

bool isSpace(char c) noexcept {
    return std::isspace(static_cast<unsigned char>(c)) != 0;
}

/// Collapses runs of whitespace to one space and trims the ends.
std::string collapseWhitespace(std::string_view s) {
    std::string out;
    out.reserve(s.size());
    bool pendingSpace = false;
    for (const char c : s) {
        if (isSpace(c)) {
            pendingSpace = !out.empty();
        } else {
            if (pendingSpace) {
                out.push_back(' ');
                pendingSpace = false;
            }
            out.push_back(c);
        }
    }
    return out;
}

} // namespace

std::string trim(std::string_view s) {
    const auto first = std::find_if_not(s.begin(), s.end(), isSpace);
    const auto last = std::find_if_not(s.rbegin(), s.rend(), isSpace).base();
    return first < last ? std::string(first, last) : std::string();
}

std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}

bool isPunctuation(char c) noexcept {
    return std::ispunct(static_cast<unsigned char>(c)) != 0;
}

std::string trimPunctuation(std::string_view s) {
    const auto first = std::find_if_not(s.begin(), s.end(), isPunctuation);
    const auto last = std::find_if_not(s.rbegin(), s.rend(), isPunctuation).base();
    return first < last ? std::string(first, last) : std::string();
}

std::string normaliseTypography(std::string_view s) {
    static const std::array<std::pair<std::string_view, std::string_view>, 8> replacements{{
        {"\xE2\x80\x98", "'"},   // left single quote
        {"\xE2\x80\x99", "'"},   // right single quote / apostrophe
        {"\xE2\x80\x9C", "\""},  // left double quote
        {"\xE2\x80\x9D", "\""},  // right double quote
        {"\xE2\x80\x93", " - "}, // en dash
        {"\xE2\x80\x94", " - "}, // em dash
        {"\xE2\x80\xA6", "..."}, // ellipsis
        {"\xC2\xA0", " "},       // non-breaking space
    }};
    std::string out;
    out.reserve(s.size());
    for (std::size_t i = 0; i < s.size();) {
        bool replaced = false;
        if (static_cast<unsigned char>(s[i]) >= 0x80) {
            for (const auto& [from, to] : replacements) {
                if (s.substr(i, from.size()) == from) {
                    out.append(to);
                    i += from.size();
                    replaced = true;
                    break;
                }
            }
        }
        if (!replaced) {
            out.push_back(s[i++]);
        }
    }
    return out;
}

Tokens tokenize(std::string_view s) {
    Tokens tokens;
    std::size_t i = 0;
    while (i < s.size()) {
        while (i < s.size() && isSpace(s[i])) {
            ++i;
        }
        const std::size_t start = i;
        while (i < s.size() && !isSpace(s[i])) {
            ++i;
        }
        if (i > start) {
            tokens.emplace_back(s.substr(start, i - start));
        }
    }
    return tokens;
}

std::vector<std::string> splitSentences(std::string_view s) {
    std::vector<std::string> sentences;
    std::size_t start = 0;

    auto emit = [&](std::size_t end) {
        std::string sentence = collapseWhitespace(s.substr(start, end - start));
        if (!sentence.empty()) {
            sentences.push_back(std::move(sentence));
        }
        start = end;
    };

    for (std::size_t i = 0; i < s.size(); ++i) {
        const char c = s[i];
        if (c == '.' || c == '!' || c == '?') {
            std::size_t end = i + 1;
            // Absorb repeated terminators ("?!", "...") and closing quotes/brackets.
            while (end < s.size() && (s[end] == '.' || s[end] == '!' || s[end] == '?' ||
                                      s[end] == '"' || s[end] == '\'' || s[end] == ')' ||
                                      s[end] == ']')) {
                ++end;
            }
            if (end == s.size() || isSpace(s[end])) {
                emit(end);
                i = end - 1;
            }
        } else if (c == '\n') {
            // A blank line (paragraph break) also ends a sentence, so headings
            // and list items without terminal punctuation stand on their own.
            std::size_t j = i + 1;
            while (j < s.size() && (s[j] == ' ' || s[j] == '\t' || s[j] == '\r')) {
                ++j;
            }
            if (j < s.size() && s[j] == '\n') {
                emit(i);
            }
        }
    }
    emit(s.size());
    return sentences;
}

} // namespace textsearch::text
