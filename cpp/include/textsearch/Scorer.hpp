#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace textsearch {

/// Statistics of one query term with respect to one document.
struct TermStatistics {
    std::uint32_t termFrequency = 0;     // tf_{t,d}
    std::size_t documentFrequency = 0;   // df_t (live documents)
    std::size_t collectionSize = 0;      // N   (live documents)
};

/// Ranking function. Score(q, d) is the sum over query terms of a per-term
/// weight; subclasses define that weight (Manning et al., Section 6.2.2).
class Scorer {
public:
    virtual ~Scorer() = default;

    [[nodiscard]] virtual double termWeight(const TermStatistics& stats) const = 0;
    [[nodiscard]] virtual std::string name() const = 0;

    /// Score(q, d) = sum over t in q of termWeight(t, d).
    [[nodiscard]] double score(const std::vector<TermStatistics>& terms) const;

    /// Factory: "overlap" or "tfidf". Throws ConfigError otherwise.
    [[nodiscard]] static std::unique_ptr<Scorer> create(std::string_view name);

protected:
    Scorer() = default;
    Scorer(const Scorer&) = default;
    Scorer& operator=(const Scorer&) = default;
};

/// Unweighted overlap score: Score(q, d) = sum tf_{t,d}.
class OverlapScorer final : public Scorer {
public:
    [[nodiscard]] double termWeight(const TermStatistics& stats) const override;
    [[nodiscard]] std::string name() const override { return "overlap"; }
};

/// TF-IDF weighted overlap: Score(q, d) = sum tf_{t,d} * log10(N / df_t).
class TfIdfScorer final : public Scorer {
public:
    [[nodiscard]] double termWeight(const TermStatistics& stats) const override;
    [[nodiscard]] std::string name() const override { return "tfidf"; }

    [[nodiscard]] static double idf(std::size_t documentFrequency, std::size_t collectionSize);
};

} // namespace textsearch
