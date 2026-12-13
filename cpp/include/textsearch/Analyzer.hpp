#pragma once

#include "textsearch/Interfaces.hpp"
#include "textsearch/TokenFilter.hpp"
#include "textsearch/Types.hpp"

#include <filesystem>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace textsearch {

class Config;

/// Linguistic preprocessing options (all configurable).
struct AnalyzerSettings {
    bool lowercase = true;
    bool removeStopWords = true;
    bool removePunctuation = true;
    bool stemming = false;
    std::filesystem::path stopWordsFile = "resources/stopwords_en.txt";
    std::string stemwordsExecutable = "stemwords";
    std::string stemmerLanguage = "english";

    [[nodiscard]] static AnalyzerSettings fromConfig(const Config& config);
};

/// Turns raw text into index terms: whitespace tokenization followed by a
/// configurable pipeline of TokenFilters applied polymorphically.
/// The same analyzer is used for documents and queries so their terms match.
class Analyzer final : public Printable {
public:
    Analyzer() = default;
    Analyzer(const Analyzer&) = delete; // owns its filters uniquely
    Analyzer& operator=(const Analyzer&) = delete;
    Analyzer(Analyzer&&) noexcept = default;
    Analyzer& operator=(Analyzer&&) noexcept = default;
    ~Analyzer() override = default;

    /// Builds the pipeline lowercase -> stop words -> punctuation -> stem,
    /// leaving out the steps the settings disable.
    [[nodiscard]] static std::unique_ptr<Analyzer> create(const AnalyzerSettings& settings);

    Analyzer& addFilter(std::unique_ptr<TokenFilter> filter);

    [[nodiscard]] Tokens analyze(std::string_view text) const;

    /// Analyzes several texts in one pass through the pipeline (one stemmer
    /// run for all of them). Result i holds the terms of texts[i].
    [[nodiscard]] TokenBatch analyzeAll(const std::vector<std::string_view>& texts) const;

    /// Identifies the pipeline configuration, e.g.
    /// "lowercase|stopwords(174)|punctuation". Stored with the index.
    [[nodiscard]] std::string signature() const;

    [[nodiscard]] std::size_t filterCount() const noexcept { return filters_.size(); }

    void print(std::ostream& os) const override;

private:
    std::vector<std::unique_ptr<TokenFilter>> filters_;
};

} // namespace textsearch
