// Stream-insertion operators for the Printable interface and search types.

#include "textsearch/Interfaces.hpp"
#include "textsearch/Search.hpp"

#include <iomanip>
#include <ostream>

namespace textsearch {

std::ostream& operator<<(std::ostream& os, const Printable& printable) {
    printable.print(os); // virtual: each class decides how it is shown
    return os;
}

std::ostream& operator<<(std::ostream& os, const SearchQuery& query) {
    os << "SearchQuery{keywords=[";
    for (std::size_t i = 0; i < query.keywords.size(); ++i) {
        os << (i == 0 ? "" : ", ") << std::quoted(query.keywords[i]);
    }
    os << "], maxResults=";
    if (query.maxResults.has_value()) {
        os << *query.maxResults;
    } else {
        os << "none";
    }
    return os << ", includeSegments=" << std::boolalpha << query.includeSegments
              << std::noboolalpha << '}';
}

std::ostream& operator<<(std::ostream& os, const SearchResult& result) {
    const auto flags = os.flags();
    const auto precision = os.precision();
    os << '#' << result.id << " \"" << result.title << "\" score=" << std::fixed
       << std::setprecision(4) << result.score;
    os.flags(flags);
    os.precision(precision);
    for (const std::string& segment : result.segments) {
        os << "\n    > " << segment;
    }
    return os;
}

} // namespace textsearch
