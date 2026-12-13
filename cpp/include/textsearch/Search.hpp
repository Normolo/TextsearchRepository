#pragma once

#include "textsearch/Types.hpp"

#include <cstddef>
#include <iosfwd>
#include <optional>
#include <string>
#include <vector>

namespace textsearch {

/// A conjunctive (AND) keyword query.
struct SearchQuery {
    std::vector<std::string> keywords;
    std::optional<std::size_t> maxResults; // nullopt = no limit
    bool includeSegments = false;
};

/// One ranked hit.
struct SearchResult {
    DocId id = 0;
    std::string title;
    double score = 0.0;
    std::vector<std::string> segments; // sentences containing a query term

    /// Ranking order: higher score first, ties broken by lower id.
    friend bool operator<(const SearchResult& a, const SearchResult& b) noexcept {
        if (a.score != b.score) {
            return a.score > b.score;
        }
        return a.id < b.id;
    }
};

std::ostream& operator<<(std::ostream& os, const SearchQuery& query);
std::ostream& operator<<(std::ostream& os, const SearchResult& result);

} // namespace textsearch
