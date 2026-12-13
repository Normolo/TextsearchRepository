#include "textsearch/Scorer.hpp"

#include "textsearch/Exceptions.hpp"
#include "textsearch/TextUtils.hpp"

#include <cmath>
#include <numeric>

namespace textsearch {

double Scorer::score(const std::vector<TermStatistics>& terms) const {
    return std::accumulate(terms.begin(), terms.end(), 0.0,
                           [this](double sum, const TermStatistics& stats) {
                               return sum + termWeight(stats); // virtual call
                           });
}

std::unique_ptr<Scorer> Scorer::create(std::string_view name) {
    const std::string key = text::toLower(std::string(name));
    if (key == "overlap" || key == "tf") {
        return std::make_unique<OverlapScorer>();
    }
    if (key == "tfidf" || key == "tf-idf") {
        return std::make_unique<TfIdfScorer>();
    }
    throw ConfigError("unknown ranking scheme '" + std::string(name) +
                      "' (expected 'overlap' or 'tfidf')");
}

double OverlapScorer::termWeight(const TermStatistics& stats) const {
    return static_cast<double>(stats.termFrequency);
}

double TfIdfScorer::idf(std::size_t documentFrequency, std::size_t collectionSize) {
    if (documentFrequency == 0 || collectionSize == 0) {
        return 0.0;
    }
    return std::log10(static_cast<double>(collectionSize) /
                      static_cast<double>(documentFrequency));
}

double TfIdfScorer::termWeight(const TermStatistics& stats) const {
    return static_cast<double>(stats.termFrequency) *
           idf(stats.documentFrequency, stats.collectionSize);
}

} // namespace textsearch
